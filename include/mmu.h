#ifndef MMU_H
#define MMU_H

#define PAGE_SIZE 256
#define MAX_PROCS 4 // pids 1 to 3, 0 means none
 
// Read one byte. Returns 1 if read, 0 if page fault.
int mmu_read(int pid, int address, unsigned char *value);
 
// Copy a page into RAM, evicting one if full.
void mmu_load(int pid, int page, const unsigned char *data);

static int find_frame(void);

// Free all of a process's frames, page table entries, and TLB slots.
void mmu_free(int pid);
 
// Print the TLB hit rate and page fault rate.
void mmu_print_stats(void);


#endif