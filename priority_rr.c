/*
 * priority_rr.c
 *
 * Preemptive priority scheduler with round robin, for the OS simulator.
 *
 * - There is one FIFO ready queue per priority level.
 * - The highest priority process that is ready always runs first.
 * - Processes with the same priority take turns, QUANTUM ticks each.
 * - The scheduler never knows how long a process still needs to run.
 *
 * The kernel loop calls these functions:
 *   sched_ready()  a process is new, or has finished waiting
 *   sched_pick()   get the process that should run this tick
 *   sched_tick()   the running process used one tick
 *   sched_block()  the running process must wait (such as on a page fault)
 *   sched_exit()   the running process is finished
 */
#include <stddef.h>

#define QUANTUM 3
#define NUM_PRIORITIES 10 /* 0 is the lowest, 9 is the highest */

typedef enum { READY, RUNNING, BLOCKED, DONE } State;

typedef struct Process {
    int pid;
    int priority;         /* 0 to NUM_PRIORITIES - 1 */
    State state;
    int ticks_left;       /* ticks left in this turn */
    struct Process *next; /* next process in the same ready queue */
} Process;

typedef struct {
    Process *head;
    Process *tail;
} Queue;

static Queue ready[NUM_PRIORITIES];
static Process *running = NULL;

/* Highest priority level with a process waiting, or -1 if there is none. */
static int highest_ready(void) {
    for (int p = NUM_PRIORITIES - 1; p >= 0; p--) {
        if (ready[p].head != NULL)
            return p;
    }
    return -1;
}

/* Put a process at the back of the queue for its priority. */
void sched_ready(Process *p) {
    Queue *q = &ready[p->priority];

    p->state = READY;
    p->next = NULL;

    if (q->tail == NULL)
        q->head = p;
    else
        q->tail->next = p;
    q->tail = p;
}

/* Return the process to run this tick, or NULL if the CPU is idle. */
Process *sched_pick(void) {
    int top = highest_ready();

    /* Preempt: something more important is waiting. */
    if (running != NULL && top > running->priority) {
        sched_ready(running);
        running = NULL;
    }

    /* The CPU is free, so take the first process from the top queue. */
    if (running == NULL && top != -1) {
        Queue *q = &ready[top];

        running = q->head;
        q->head = running->next;
        if (q->head == NULL)
            q->tail = NULL;

        running->next = NULL;
        running->state = RUNNING;
        running->ticks_left = QUANTUM;
    }

    return running;
}

/* Timer interrupt: when the turn is over, go to the back of the line. */
void sched_tick(void) {
    if (running == NULL)
        return;

    running->ticks_left--;
    if (running->ticks_left == 0) {
        sched_ready(running);
        running = NULL;
    }
}

/* Take the running process off the CPU until sched_ready() is called on it. */
void sched_block(void) {
    if (running == NULL)
        return;

    running->state = BLOCKED;
    running = NULL;
}

/* The running process is finished and won't be scheduled again. */
void sched_exit(void) {
    if (running == NULL)
        return;

    running->state = DONE;
    running = NULL;
}
