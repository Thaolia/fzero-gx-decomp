#include "types.h"

#ifdef __MWERKS__
typedef struct OSMutex OSMutex;
typedef struct OSThread OSThread;

struct OSMutex {
    u8 pad0[0x8];
    OSMutex *queueHead;
    OSMutex *queueTail;
    OSMutex *next;
    OSMutex *prev;
};

struct OSThread {
    u8 pad0[0x2F4];
    OSMutex *mutexQueueHead;
    OSMutex *mutexQueueTail;
};
#define MUTEX_QUEUE_HEAD(t) ((t)->mutexQueueHead)
#define MUTEX_QUEUE_TAIL(t) ((t)->mutexQueueTail)
#define MUTEX_NEXT(m) ((m)->next)
#define MUTEX_PREV(m) ((m)->prev)
#define MUTEX_CLEAR(m, zero) ((m)->queueTail = (zero), (m)->queueHead = (zero))
#else
/* The thread and mutex records carry pointers: use the real layout (retail's queueHead is the owner thread, queueTail the lock count). */
#include "dolphin/os/OSThread.h"
#define MUTEX_QUEUE_HEAD(t) ((t)->queueMutex.head)
#define MUTEX_QUEUE_TAIL(t) ((t)->queueMutex.tail)
#define MUTEX_NEXT(m) ((m)->link.next)
#define MUTEX_PREV(m) ((m)->link.prev)
#define MUTEX_CLEAR(m, zero) ((m)->count = 0, (m)->thread = 0)
#endif

extern void OSWakeupThread(OSMutex *);

void __OSUnlockAllMutex(OSThread *thread) {
    OSMutex *mutex;
    OSMutex *next;
    OSMutex *zero = 0;

    while (MUTEX_QUEUE_HEAD(thread) != NULL) {
        mutex = MUTEX_QUEUE_HEAD(thread);
        next = MUTEX_NEXT(mutex);
        if (next == NULL) {
            MUTEX_QUEUE_TAIL(thread) = zero;
        } else {
            MUTEX_PREV(next) = zero;
        }
        MUTEX_QUEUE_HEAD(thread) = next;
        MUTEX_CLEAR(mutex, zero);
        OSWakeupThread(mutex);
    }
}
