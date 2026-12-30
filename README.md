# Operating System Simulation 
A small operating system simulator written in C. It simulates a kernel, processes, context switching, memory, and a disk.
It runs as a normal program, so it doesn't boot or control real hardware. It has no device drivers, networking, or security.

I wrote memory management and scheduling algorithms for an operating systems course and thought it was fun, so I decided to finish a simulated OS since I had already done about a third through the course.
I also wanted to remember how an OS works, so it cemented the completion of this project.

## Run on Windows
```
gcc -Wall -Wextra -Iinclude shell.c kernel.c mmu.c priority_rr.c -o sim
```

## Main parts
* Process manager: keeps track of each process and its state (ready, running, blocked, done).
* Memory manager: gives each process its own page table and handles page faults.
* System calls and interrupts: lets processes ask the kernel for things, and ends a process's turn when its time is up.
* Simple File system: creates, reads, writes, and deletes files on a fake disk.
* Simple Shell: takes commands like run, ps, mem, ls, and cat.

## File Structure 
```
headers in include because they are all used in shell.c 

|- include/
    |- kernel.h
    |- mmu.h
    |- priority_rr.h
|- kernel.c
|- mmu.c
|- priority_rr.c
|- shell.c
|- README.md
|- memory.txt
|- .gitignore

```

## Files  
`priority_rr.c` - Simulates the CPU scheduler. Each process runs for a fixed amount of time, then goes to the back of the line so the next one can run. Goes through each tasks in a certain priority level (All round robin all priortiy 10 tasks, once all level 10 tasks are done, then all 9 tasks...).

`mmu.c` - Simulates the memory management unit. It translates virtual addresses to physical ones using a TLB and page tables. When RAM is full, it replaces the least recently used page. 

`shell.c` - Entry point for program. Simulates a terminal shell, puts you in a loop until you use the 'exit' command.

`kernel.c` - 

`memory.txt` - The list of memory addresses that the simulated processes access. 
