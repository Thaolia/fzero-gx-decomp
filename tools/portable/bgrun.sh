#!/bin/bash
# bgrun.sh: a chain of commands that outlives the call that started it, with a log, a witness file and an exit status you can wait for.
#
#   tools/portable/bgrun.sh [--dir D] [--nice N] [--detach] [--force] [--allow-main] NAME -- 'cmd1 && cmd2 ; cmd3'   run the chain, status in D/NAME.exit
#   tools/portable/bgrun.sh [--dir D] [--nice N] [--detach] [--force] NAME --chain-and -- 'step1' 'step2' ...   steps joined by &&
#   tools/portable/bgrun.sh --wait NAME [--timeout SECS] [--dir D]                             block until the chain ended, print its status
#   tools/portable/bgrun.sh --status NAME [--dir D]                                            running (pid) | done (status) | unknown
#   tools/portable/bgrun.sh --kill NAME [--timeout SECS] [--dir D]                             stop the chain's whole process group, once
#   tools/portable/bgrun.sh --who                                                              the chain that holds this work copy, if any
#
# Why (r730). A background task of an agent tool ends when its command returns. `( long chain ) &` returns at once: the task is reported
# finished while the subshell still runs, its output is lost and nobody waits for the end of the chain. Two ways that work:
#   * foreground form: give `bgrun.sh NAME -- 'chain'` AS the background command (run_in_background of the tool): it returns when the chain
#     ends, so the notification of the tool is the end of the chain; the files below hold the log and the status for whoever reads later;
#   * --detach: the chain runs in a session of its own (setsid), bgrun.sh returns at once and prints the pid; wait with `--wait NAME`
#     (a loop on the witness file, never `pgrep -f NAME`: the shell that runs the loop contains the pattern and finds itself).
# Files (D = --dir, $BGRUN_DIR or .fzgx/portable/bgrun under the repository root; .fzgx is never deleted):
#   NAME.log    stdout and stderr of the chain
#   NAME.pid    pid of the process that runs the chain (removed at the end)
#   NAME.pgid   process group (= session) of the chain itself, the target of --kill (removed at the end)
#   NAME.exit   exit status of the chain, written ONCE at the end (a signal: 128+N); the witness: it exists only when the chain is over,
#               and a previous run's file is removed at the start, so a stale witness never answers for a new chain
#   NAME.done   the same, an empty file: `until [ -e D/NAME.done ]; do sleep 5; done` for a Monitor
# The chain is one string run by `bash -c` from the repository root, at `nice -n 15` by default (--nice 0: none).
#
# One chain per work copy (r850). Two chains in one tree overlap: the second `configure.py` rewrites build.ninja under the first gate, a
# killed gate's tail steps still run. bgrun.sh therefore holds `.fzgx/portable/bgrun.lock` (an flock on the repository root, NOT on --dir:
# every agent passes the same --dir ../bg for different work copies) from the start of the chain to its end, and REFUSES to start another
# one in the same tree: message on stderr, exit 2, nothing removed. The lock belongs to the chain's wrapper process, so a crashed or
# SIGKILLed chain never leaves a stale lock, and a chain whose runner was SIGKILLed keeps it until the chain ends (--kill NAME ends it);
# the chain's own commands do not inherit it. --force starts anyway (and takes no lock).
# --wait, --status, --kill and --who never take the lock.
#
# Main-tree guard (r10). The chain runs in the root of the bgrun.sh file that is called, wherever you stand: calling the MAIN tree's
# bgrun.sh from a work-copy session once ran ninja in the main tree (never run ninja / configure.py / dtk / gate.py there by hand).
# bgrun.sh therefore REFUSES (stderr, exit 2, nothing created) a chain whose text contains `ninja`, `configure.py`, `dtk` or `gate.py`
# when ALL of these hold: the environment variable CLAUDECODE is set (an agent session; a human shell keeps the old behaviour), the root
# holds no work-copy marker (`.fzgx_workcopy`, or `.fzgx/workcopy` of copies made before r10: both written by mkworkcopy.sh), and
# --allow-main was not given. The message names the bgrun.sh of the work copy you are standing in, when there is one.
# The test is on the chain's text only: a script that runs ninja behind another name is not seen.
#
# Tail steps (r850). `gate.py ... ; configure.py ; linkcheck` runs the tail after a failed or killed gate. Join the steps with && , or let
# --chain-and do it: `bgrun.sh --detach g1 --chain-and -- 'python3 tools/portable/gate.py' 'python3 configure.py' 'python3 tools/portable/linkcheck.py'`
# (each step runs in its own subshell, the chain stops at the first step that fails, its status is that step's).
# A `;` after a gate.py step is reported in the log's first lines.
#
# --kill NAME sends SIGTERM ONCE to the chain's process group and to the rest of its session (never SIGKILL: gate.py starts its steps in sessions of their own and its
# SIGTERM handler is what stops them and releases its locks), waits for the group to end (--timeout, default 20 s), writes NAME.exit 143
# if the runner did not, and removes NAME.pid and NAME.pgid. A chain that is already over is reported, not an error.
# Exit status of bgrun.sh itself: the chain's (foreground form), 0 (--detach: the pid is printed), 2 refused (another chain holds the
# work copy), 64 usage, 124 --wait / --kill timed out, 1 --wait on a chain that vanished / --kill that left survivors.
set -u
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
DIR=${BGRUN_DIR:-$ROOT/.fzgx/portable/bgrun}
LOCK=$ROOT/.fzgx/portable/bgrun.lock
NICE=15
MODE=run
DETACH=0
FORCE=0
ALLOWMAIN=0
CHAINAND=0
TIMEOUT=0
NAME=
usage() { sed -n '2,51p' "$0" | sed 's/^# \{0,1\}//'; exit "${1:-64}"; }
while [ $# -gt 0 ]; do
  case "$1" in
    --dir) DIR=$2; shift 2 ;;
    --nice) NICE=$2; shift 2 ;;
    --detach) DETACH=1; shift ;;
    --force) FORCE=1; shift ;;
    --allow-main) ALLOWMAIN=1; shift ;;
    --chain-and) CHAINAND=1; shift ;;
    --timeout) TIMEOUT=$2; shift 2 ;;
    --wait) MODE=wait; NAME=$2; shift 2 ;;
    --status) MODE=status; NAME=$2; shift 2 ;;
    --kill) MODE=kill; NAME=$2; shift 2 ;;
    --who) MODE=who; shift ;;
    --child) MODE=child; shift ;;
    -h|--help) usage 0 ;;
    --) shift; break ;;
    -*) echo "bgrun: unknown option $1" >&2; exit 64 ;;
    *) if [ -z "$NAME" ]; then NAME=$1; shift; else break; fi ;;
  esac
done

holder() { cat "$LOCK" 2>/dev/null; }
if [ "$MODE" = who ]; then
  mkdir -p "$(dirname "$LOCK")"
  exec 8>>"$LOCK"
  if flock -n 8; then echo "free: no bgrun chain holds $ROOT"; exit 0; fi
  echo "held: $(holder)"; exit 0
fi

[ -n "$NAME" ] || usage
case "$NAME" in */*|*[!A-Za-z0-9._-]*) echo "bgrun: NAME is a file name (letters, digits . _ -): $NAME" >&2; exit 64 ;; esac
mkdir -p "$DIR"

alive() { [ -n "${1:-}" ] && kill -0 "$1" 2>/dev/null && [ "$(ps -o stat= -p "$1" 2>/dev/null | cut -c1)" != Z ]; }
group_alive() { [ -n "${1:-}" ] && ps -o stat= -s "$1" 2>/dev/null | grep -qv '^Z'; }

# SIGTERM once to the chain: its process group, then the other members of its session (`timeout`, setsid helpers make groups of their own).
# Never the caller's own group or session: the id must be a session of its own, i.e. the chain wrapper's pid (it writes it to NAME.pgid itself).
sigchain() {
  own="$(ps -o pgid=,sid= -p $$ 2>/dev/null | tr -s ' ')"
  case " $own " in *" $1 "*) return 0 ;; esac
  [ "${1:-0}" -gt 1 ] 2>/dev/null || return 0
  kill -TERM -- "-$1" 2>/dev/null
  for p in $(ps -o pid= -s "$1" 2>/dev/null); do [ "$p" != "$$" ] && kill -TERM "$p" 2>/dev/null; done
  return 0
}

status() {
  if [ -e "$DIR/$NAME.exit" ]; then echo "done $(cat "$DIR/$NAME.exit")"
  elif [ -e "$DIR/$NAME.pid" ] && kill -0 "$(cat "$DIR/$NAME.pid")" 2>/dev/null; then echo "running $(cat "$DIR/$NAME.pid")"
  elif [ -e "$DIR/$NAME.pid" ]; then echo "lost (the process of $NAME.pid is gone and no $NAME.exit was written: killed with SIGKILL?)"
  else echo "unknown"; fi
}

if [ "$MODE" = status ]; then status; exit 0; fi

if [ "$MODE" = wait ]; then
  start=$SECONDS
  while [ ! -e "$DIR/$NAME.exit" ]; do
    if [ -e "$DIR/$NAME.pid" ] && ! kill -0 "$(cat "$DIR/$NAME.pid")" 2>/dev/null && [ ! -e "$DIR/$NAME.exit" ]; then
      echo "bgrun: $NAME: $(status)" >&2; exit 1
    fi
    if [ ! -e "$DIR/$NAME.pid" ] && [ ! -e "$DIR/$NAME.exit" ]; then echo "bgrun: $NAME: never started in $DIR" >&2; exit 1; fi
    if [ "$TIMEOUT" -gt 0 ] && [ $((SECONDS - start)) -ge "$TIMEOUT" ]; then echo "bgrun: $NAME: still running after ${TIMEOUT}s" >&2; exit 124; fi
    sleep 1
  done
  rc=$(cat "$DIR/$NAME.exit"); echo "$rc"; exit "$rc"
fi

if [ "$MODE" = kill ]; then
  limit=$TIMEOUT; [ "$limit" -gt 0 ] || limit=20
  pid=$(cat "$DIR/$NAME.pid" 2>/dev/null || true); pg=$(cat "$DIR/$NAME.pgid" 2>/dev/null || true)
  if [ -e "$DIR/$NAME.exit" ] && ! group_alive "$pg"; then echo "bgrun: $NAME already over: $(status)"; rm -f "$DIR/$NAME.pid" "$DIR/$NAME.pgid"; exit 0; fi
  if [ -z "$pid$pg" ]; then echo "bgrun: $NAME: no pid or pgid file in $DIR: nothing to kill" >&2; exit 1; fi
  if alive "$pid"; then
    kill -TERM "$pid" 2>/dev/null         # the runner's trap sends SIGTERM to the group, waits for it, writes NAME.exit 143 and the cleanup
  elif group_alive "$pg"; then
    sigchain "$pg"                        # the runner is gone (SIGKILL) but its chain is not: the group is all that is left
  fi
  start=$SECONDS
  while { alive "$pid" || group_alive "$pg"; } && [ $((SECONDS - start)) -lt "$limit" ]; do sleep 0.2; done
  if alive "$pid" || group_alive "$pg"; then
    echo "bgrun: $NAME: still alive ${limit}s after SIGTERM (pid ${pid:-?}, group ${pg:-?}); not escalated: look at it with ps -o pid,stat,cmd -s ${pg:-?}" >&2
    exit 124
  fi
  [ -e "$DIR/$NAME.exit" ] || { echo 143 > "$DIR/$NAME.exit.tmp" && mv "$DIR/$NAME.exit.tmp" "$DIR/$NAME.exit"; : > "$DIR/$NAME.done"; }
  rm -f "$DIR/$NAME.pid" "$DIR/$NAME.pgid"
  echo "bgrun: $NAME killed ($(status))"
  exit 0
fi

# run / child: the chain
[ $# -ge 1 ] || { echo "bgrun: no command after --" >&2; exit 64; }
if [ "$CHAINAND" = 1 ]; then
  CHAIN=
  for step in "$@"; do CHAIN="${CHAIN:+$CHAIN && }($step)"; done
else
  CHAIN="$*"
fi

if [ "$MODE" = run ] && [ "$ALLOWMAIN" = 0 ] && [ -n "${CLAUDECODE:-}" ] && [ ! -e "$ROOT/.fzgx_workcopy" ] && [ ! -e "$ROOT/.fzgx/workcopy" ] \
   && printf '%s' "$CHAIN" | grep -Eq '(^|[^A-Za-z0-9_])(ninja|dtk)([^A-Za-z0-9_]|$)|configure\.py|gate\.py'; then
  echo "bgrun: refused: this chain runs ninja / configure.py / dtk / gate.py and $ROOT is not a work copy (no .fzgx_workcopy marker): it would build in the main tree." >&2
  here=$(git -C "$PWD" rev-parse --show-toplevel 2>/dev/null || true)
  if [ -n "$here" ] && [ "$here" != "$ROOT" ] && { [ -e "$here/.fzgx_workcopy" ] || [ -e "$here/.fzgx/workcopy" ]; } && [ -x "$here/tools/portable/bgrun.sh" ]; then
    echo "  use the bgrun.sh of your work copy: $here/tools/portable/bgrun.sh" >&2
  else
    echo "  use the bgrun.sh of your work copy (<copy>/tools/portable/bgrun.sh, a copy made by mkworkcopy.sh)" >&2
  fi
  echo "  (a deliberate run in this tree: --allow-main)" >&2
  exit 2
fi

if [ "$MODE" = run ] && [ "$FORCE" = 0 ]; then     # the lock is taken BEFORE anything of a running chain is touched (its witness files)
  mkdir -p "$(dirname "$LOCK")"
  exec 9>>"$LOCK"
  if ! flock -n 9; then
    echo "bgrun: refused: another bgrun chain is alive in this work copy ($ROOT)." >&2
    echo "  holder: $(holder)" >&2
    echo "  wait for it: tools/portable/bgrun.sh --wait NAME --dir DIR; stop it: tools/portable/bgrun.sh --kill NAME --dir DIR; or start anyway with --force" >&2
    exit 2
  fi
fi
record() { printf 'name=%s pid=%s dir=%s since=%s chain=%s\n' "$NAME" "$1" "$DIR" "$(date '+%F %T')" "${CHAIN:0:200}" > "$LOCK" 2>/dev/null || true; }

if [ "$MODE" = run ] && [ "$DETACH" = 1 ]; then
  rm -f "$DIR/$NAME.exit" "$DIR/$NAME.done" "$DIR/$NAME.pgid"
  nohup setsid "$0" --dir "$DIR" --nice "$NICE" $([ "$FORCE" = 1 ] && echo --force) --child "$NAME" -- "$CHAIN" >/dev/null 2>&1 < /dev/null &
  echo "$!" > "$DIR/$NAME.pid"        # so that a --wait right after this call sees the chain (the child writes its own pid again)
  [ "$FORCE" = 1 ] || record "$!"
  echo "$!"
  exit 0                               # fd 9 (the lock) stays open in the child only
fi
rm -f "$DIR/$NAME.exit" "$DIR/$NAME.done" "$DIR/$NAME.pgid"
echo $$ > "$DIR/$NAME.pid"
[ "$FORCE" = 1 ] || record "$$"
PG=
finish() {
  rc=$1
  echo "$rc" > "$DIR/$NAME.exit.tmp" && mv "$DIR/$NAME.exit.tmp" "$DIR/$NAME.exit"
  : > "$DIR/$NAME.done"
  rm -f "$DIR/$NAME.pid"
  PG=$(cat "$DIR/$NAME.pgid" 2>/dev/null || true)
  group_alive "$PG" || rm -f "$DIR/$NAME.pgid"
  exit "$rc"
}
BG=
stop() {      # a signal: SIGTERM once to the chain's group (not to this shell), wait for it, then the witness says 128+N
  trap '' TERM INT HUP
  n=0; while [ ! -s "$DIR/$NAME.pgid" ] && alive "$BG" && [ $n -lt 100 ]; do sleep 0.05; n=$((n + 1)); done   # the wrapper has not written its id yet
  PG=$(cat "$DIR/$NAME.pgid" 2>/dev/null || true)
  if [ -n "$PG" ]; then
    sigchain "$PG"
    n=0; while group_alive "$PG" && [ $n -lt 100 ]; do sleep 0.2; n=$((n + 1)); done
    group_alive "$PG" && echo "bgrun $NAME: group $PG still alive after SIGTERM (not escalated)" >> "$DIR/$NAME.log"
  fi
  finish "$1"
}
trap 'stop 143' TERM
trap 'stop 130' INT
trap 'stop 129' HUP
cd "$ROOT" || finish 1
case "$CHAIN" in *gate.py*\;*) echo "bgrun $NAME: WARNING: a ';' after a gate.py step: the steps behind it run even when the gate fails or is killed; use && or --chain-and" > "$DIR/$NAME.log" ;; *) : > "$DIR/$NAME.log" ;; esac
# the chain gets a session of its own (its group is what --kill and a signal reach). Its wrapper keeps the lock (fd 9) for as long as the
# chain's main process lives, even if this runner is SIGKILLed; the chain's own commands do not inherit it (a daemon it leaves behind must not hold it)
CHAIN="$CHAIN" NICE="$NICE" NAME="$NAME" RUNNER=$$ PGFILE="$DIR/$NAME.pgid" setsid -w bash -c '
  echo $$ > "$PGFILE"
  echo "bgrun $NAME: $(date "+%F %T") pid $RUNNER: $CHAIN"
  if [ "$NICE" != 0 ]; then nice -n "$NICE" bash -c "$CHAIN" 9>&-; else bash -c "$CHAIN" 9>&-; fi
  rc=$?
  echo "bgrun $NAME: $(date "+%F %T") exit $rc"
  exit "$rc"' >> "$DIR/$NAME.log" 2>&1 &
BG=$!
wait "$BG"
finish "$?"
