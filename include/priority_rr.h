#ifndef PRIORITY_RR_H
#define PRIORITY_RR_H

typedef enum { READY, RUNNING, BLOCKED, DONE } State;

typedef struct Process {
    int pid;
    int priority;         // 0 is the lowest, 9 is the highest
    State state;
    int ticks_left;       // ticks left in this turn
    struct Process *next; // next process in the same ready queue
} Process;

// A process is new, or has finished waiting. Puts it in line for the CPU.
void sched_ready(Process *p);

// Get the process that should run this tick, or NULL if there is none.
Process *sched_pick(void);

// The running process used one tick.
void sched_tick(void);

// The running process has to wait (page fault).
void sched_block(void);

// The running process is finished.
void sched_exit(void);

#endif