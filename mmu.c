/*
mmu.c 

 The simulated RAM is a 2D array. The row is the frame number and the
 column is the offset inside that frame. Together they make a physical
 address, and the value stored there is one byte.
 
  Example: ram[3][10] is frame 3, offset 10
           physical address = 3 * 256 + 10 = 778

*/
#include <stdio.h>

#include "mmu.h"
#define NUM_PAGES 256
#define NUM_FRAMES 16
#define TLB_SIZE 8

// Useful structs
// One row of a page table
typedef struct { 
    int valid; // 1 = page is in RAM, 0 = page fault
    int frame; // matters if valid is 1
 } PageEntry;

// A frame
typedef struct {
    int pid; // 0 = free
    int page;
    int used;
 } Frame;

// One TLB slot/entry, saved recent lookup
 typedef struct {
    int pid; // process it belongs to, 0 = empty slot
    int page; 
    int frame; // 1 = accessed recently 0 means no so can be evicted
 } TlbEntry;
 
/* Counters for statistics such as hit rate, fault rate, etc*/ 
typedef struct { 
    int accesses; 
    int tlb_hits; 
    int page_faults; 
} Stats;

// Global Variable
static unsigned char ram[NUM_FRAMES][PAGE_SIZE]; // Simulated RAM 
static PageEntry page_table[MAX_PROCS][NUM_PAGES]; 
static Frame frames[NUM_FRAMES];
static TlbEntry tlb[TLB_SIZE];
static int tlb_next = 0; // next tlb slot
static Stats stats; // final statstics after program run

// Look for frame in TLB
// Returns the frame, or -1 if it's not in the TLB. 
static int tlb_lookup(int pid, int page) {
    // loop from 0 to TLB_SIZE to look for frame
    for(int i = 0; i < TLB_SIZE; i++){
        if(tlb[i].pid == pid && tlb[i].page == page)
            return tlb[i].frame; 
    }
    // frame not found
    return -1;
}

// Add an entry to tlb, replace the oldest one (FIFO) 
static void tlb_add(int pid, int page, int frame) {
    tlb[tlb_next].pid = pid;
    tlb[tlb_next].page = page;
    tlb[tlb_next].frame = frame;
    // move tlb_next up by 1, wrapping back to 0 at TLB_SIZE
    tlb_next ++;
    if(tlb_next == TLB_SIZE)
        tlb_next = 0;
}

// Read one byte. Returns 1 if read, 0 if  page fault.
int mmu_read(int pid, int address, unsigned char *value);

// Copy a page into RAM, evicting one if full.
void mmu_load(int pid, int page, const unsigned char *data);

// Pick a frame to use: a free one, or evict one with the clock algorithm.
static int find_frame(void);

// Free all of a process's frames, page table entries, and TLB slots.
void mmu_free(int pid);

// Print the TLB hit rate and page fault rate.
void mmu_print_stats(void){
    if (stats.accesses == 0) {
        printf("no memory accesses yet\n");
        return;
    }
}