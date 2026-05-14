#ifndef OSCFG_H
#define OSCFG_H

#define MLQ_SCHED 1
#define MAX_PRIO 140

#define MM_PAGING
// #define MM_FIXED_MEMSZ // khi chay MLQ vs Syscall
#define VMDBG 1 // Khi chay singleCPU thi khong can debug VM
#define MMDBG 1  // Khi chay scheduler thi khong can debug MM
#define IODUMP 1
#define PAGETBL_DUMP 1

#endif