#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include <dolphin/os/OSInterrupt.h>

#define MAX_QUEUES 4

typedef struct {
    DVDCommandBlock *next;
    DVDCommandBlock *prev;
} DVDQueue;

extern DVDQueue WaitingQueue[MAX_QUEUES];

/* a queue head is a DVDQueue (next and prev only), not a whole command block: the host reaches it through its own type */
#ifdef __MWERKS__
#define QUEUE(q) (q)
#else
#define QUEUE(q) ((DVDQueue *)(q))
#endif

void __DVDClearWaitingQueue(void) {
    u32 i;
    for (i = 0; i < MAX_QUEUES; i++) {
        DVDCommandBlock *q = (DVDCommandBlock *)&WaitingQueue[i];
        QUEUE(q)->next = q;
        QUEUE(q)->prev = q;
    }
}

BOOL __DVDPushWaitingQueue(s32 prio, DVDCommandBlock *block) {
    BOOL enabled;
    DVDCommandBlock *q;

    enabled = OSDisableInterrupts();
    q = (DVDCommandBlock *)&WaitingQueue[prio];
    QUEUE(q)->prev->next = block;
    block->prev = QUEUE(q)->prev;
    block->next = q;
    QUEUE(q)->prev = block;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

static inline DVDCommandBlock *PopWaitingQueuePrio(s32 prio) {
    DVDCommandBlock *tmp;
    BOOL enabled;
    DVDCommandBlock *q;

    enabled = OSDisableInterrupts();
    q = (DVDCommandBlock *)&WaitingQueue[prio];
    tmp = QUEUE(q)->next;
    QUEUE(q)->next = tmp->next;
    tmp->next->prev = q;
    OSRestoreInterrupts(enabled);
    tmp->next = NULL;
    tmp->prev = NULL;
    return tmp;
}

DVDCommandBlock *__DVDPopWaitingQueue(void) {
    u32 i;
    BOOL enabled;
    DVDCommandBlock *q;

    enabled = OSDisableInterrupts();
    for (i = 0; i < MAX_QUEUES; i++) {
        q = (DVDCommandBlock *)&WaitingQueue[i];
        if (QUEUE(q)->next != q) {
            OSRestoreInterrupts(enabled);
            return PopWaitingQueuePrio(i);
        }
    }
    OSRestoreInterrupts(enabled);
    return NULL;
}

BOOL __DVDCheckWaitingQueue(void) {
    u32 i;
    BOOL enabled;
    DVDCommandBlock *q;

    enabled = OSDisableInterrupts();
    for (i = 0; i < MAX_QUEUES; i++) {
        q = (DVDCommandBlock *)&WaitingQueue[i];
        if (QUEUE(q)->next != q) {
            OSRestoreInterrupts(enabled);
            return TRUE;
        }
    }
    OSRestoreInterrupts(enabled);
    return FALSE;
}

BOOL __DVDDequeueWaitingQueue(DVDCommandBlock *block) {
    BOOL enabled;
    DVDCommandBlock *prev;
    DVDCommandBlock *next;

    enabled = OSDisableInterrupts();
    prev = block->prev;
    next = block->next;
    if (prev == NULL || next == NULL) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }
    prev->next = next;
    next->prev = prev;
    OSRestoreInterrupts(enabled);
    return TRUE;
}
