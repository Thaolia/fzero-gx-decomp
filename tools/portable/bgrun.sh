#!/bin/bash
# bgrun.sh: a chain of commands that outlives the call that started it, with a log, a witness file and an exit status you can wait for.
#
#   tools/portable/bgrun.sh [--dir D] [--nice N] [--detach] NAME -- 'cmd1 && cmd2 ; cmd3'   run the chain, status in D/NAME.exit
#   tools/portable/bgrun.sh --wait NAME [--timeout SECS] [--dir D]                             block until the chain ended, print its status
#   tools/portable/bgrun.sh --status NAME [--dir D]                                            running (pid) | done (status) | unknown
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
#   NAME.exit   exit status of the chain, written ONCE at the end (a signal: 128+N); the witness: it exists only when the chain is over,
#               and a previous run's file is removed at the start, so a stale witness never answers for a new chain
#   NAME.done   the same, an empty file: `until [ -e D/NAME.done ]; do sleep 5; done` for a Monitor
# The chain is one string run by `bash -c` from the repository root, at `nice -n 15` by default (--nice 0: none).
# Exit status of bgrun.sh itself: the chain's (foreground form), 0 (--detach: the pid is printed), 64 usage, 124 --wait timed out.
set -u
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
DIR=${BGRUN_DIR:-$ROOT/.fzgx/portable/bgrun}
NICE=15
MODE=run
DETACH=0
TIMEOUT=0
NAME=
usage() { sed -n '2,24p' "$0" | sed 's/^# \{0,1\}//'; exit 64; }
while [ $# -gt 0 ]; do
  case "$1" in
    --dir) DIR=$2; shift 2 ;;
    --nice) NICE=$2; shift 2 ;;
    --detach) DETACH=1; shift ;;
    --timeout) TIMEOUT=$2; shift 2 ;;
    --wait) MODE=wait; NAME=$2; shift 2 ;;
    --status) MODE=status; NAME=$2; shift 2 ;;
    --child) MODE=child; shift ;;
    -h|--help) usage ;;
    --) shift; break ;;
    -*) echo "bgrun: unknown option $1" >&2; exit 64 ;;
    *) if [ -z "$NAME" ]; then NAME=$1; shift; else break; fi ;;
  esac
done
[ -n "$NAME" ] || usage
case "$NAME" in */*|*[!A-Za-z0-9._-]*) echo "bgrun: NAME is a file name (letters, digits . _ -): $NAME" >&2; exit 64 ;; esac
mkdir -p "$DIR"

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

# run / child: the chain
[ $# -ge 1 ] || { echo "bgrun: no command after --" >&2; exit 64; }
CHAIN="$*"
if [ "$MODE" = run ] && [ "$DETACH" = 1 ]; then
  rm -f "$DIR/$NAME.exit" "$DIR/$NAME.done"
  nohup setsid "$0" --dir "$DIR" --nice "$NICE" --child "$NAME" -- "$CHAIN" >/dev/null 2>&1 < /dev/null &
  echo "$!" > "$DIR/$NAME.pid"        # so that a --wait right after this call sees the chain (the child writes its own pid again)
  echo "$!"
  exit 0
fi
rm -f "$DIR/$NAME.exit" "$DIR/$NAME.done"
echo $$ > "$DIR/$NAME.pid"
finish() {
  rc=$1
  echo "$rc" > "$DIR/$NAME.exit.tmp" && mv "$DIR/$NAME.exit.tmp" "$DIR/$NAME.exit"
  : > "$DIR/$NAME.done"
  rm -f "$DIR/$NAME.pid"
  exit "$rc"
}
BG=
stop() {      # a signal: the chain goes too (its children first), then the witness says 128+N
  if [ -n "$BG" ]; then pkill -TERM -P "$BG" 2>/dev/null; kill -TERM "$BG" 2>/dev/null; fi
  finish "$1"
}
trap 'stop 143' TERM
trap 'stop 130' INT
trap 'stop 129' HUP
cd "$ROOT" || finish 1
{
  echo "bgrun $NAME: $(date '+%F %T') pid $$: $CHAIN"
  if [ "$NICE" != 0 ]; then nice -n "$NICE" bash -c "$CHAIN"; else bash -c "$CHAIN"; fi
  rc=$?
  echo "bgrun $NAME: $(date '+%F %T') exit $rc"
  exit "$rc"
} > "$DIR/$NAME.log" 2>&1 &
BG=$!
wait "$BG"
finish "$?"
