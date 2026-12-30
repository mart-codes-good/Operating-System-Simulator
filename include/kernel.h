#ifndef KERNEL_H
#define KERNEL_H

int kernel_run(const char*name);

void kernel_tick(void);

void kernel_print_processes(void);

#endif