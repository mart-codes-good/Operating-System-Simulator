/*
kernel.c
 
Connects the scheduler (priority_rr.c) and the memory manager (mmu.c).
 
Each tick, the kernel:
 1. wakes up processes whose page has finished loading
 2. asks the scheduler which process should run
 3. reads that process's next memory address
 4. blocks the process if there was a page fault
*/
#include <stdio.h>
#include "kernel.h"
#include "mmu.h"
#include "priority_rr.h"
 
#define MAX_ADDRESSES 100
#define DISK_TICKS 5 // how long a page takes to load after a page fault
 
// Everything the kernel remembers about one running program
typedef struct {
    Process process;              // the part the scheduler uses
    int addresses[MAX_ADDRESSES]; // its addresses from memory.txt
    int count;                    // how many addresses it has
    int next;                     // which address it reads next
    int wake_at;                  // if blocked, the tick when its page is ready
} Job;
 
// Global variables
static Job jobs[MAX_PROCS]; // jobs[1] is pid 1, jobs[0] is not used
static int now = 0;         // the current tick
 
// Read a process's addresses from memory.txt into its job.
// Returns 1 if it worked, 0 if the file could not be opened.
static int load_addresses(int pid) {
    (void)pid;
    return 0;
}
 
// Load the page for every blocked process that is done waiting.
static void wake_blocked(void) {
    
}
 
// Start a program. Returns its pid, or -1 if it can't be started.
int kernel_run(const char *name) {
    (void)name;
    return -1;
}
 
// Move the whole simulation forward by one tick.
void kernel_tick(void) {
    now++;
    wake_blocked();
    
}
 
// Print every process and its state (the ps command).
void kernel_print_processes(void) {
    
}
