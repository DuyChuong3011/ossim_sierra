/*
 * Copyright (C) 2025 pdnguyen of HCMC University of Technology VNU-HCM
 */

/* Sierra release
 * Source Code License Grant: The authors hereby grant to Licensee
 * personal permission to use and modify the Licensed Source Code
 * for the sole purpose of studying while attending the course CO2018.
 */

#include "common.h"
#include "syscall.h"
#include "stdio.h"
#include "libmem.h"
#include <stdlib.h>
#include <string.h>
#include  "queue.h"
#include "sched.h"
int __sys_killall(struct pcb_t *caller, struct sc_regs* regs)
{
    char proc_name[100];
    uint32_t data;

    //hardcode for demo only
    uint32_t memrg = regs->a1;
    
    /* TODO: Get name of the target proc */
    //proc_name = libread..
    int i = 0;
    data = 0;
    while(data != -1){
        libread(caller, memrg, i, &data);
        proc_name[i]= data;
        if(data == -1) proc_name[i]='\0';
        i++;
    }
    printf("The procname retrieved from memregionid %d is \"%s\"\n", memrg, proc_name);

    /* TODO: Traverse proclist to terminate the proc
     *       stcmp to check the process match proc_name
     */
    //caller->running_list
    //caller->mlq_ready_queu
    for (int prio = 0; prio < MAX_PRIO; prio++) {
        struct queue_t *q = &caller->mlq_ready_queue[prio];
        // struct queue_t *q = &caller->running_list;
        int j = 0;
        while (j < q->size) {
            struct pcb_t *p = q->proc[j];
            if (strcmp(p->path, proc_name) == 0) {
                printf("[killall] Terminating PID %d: %s\n", p->pid, p->path);
                for (int k = j + 1; k < q->size; ++k){
                    q->proc[k-1] = q->proc[k];
                }
                    
                q->size--;
                free_pcb_memph(p);
                free(p);
            }else{
                j++;
            }
            /* TODO Maching and terminating 
            *       all processes with given
            *        name in var proc_name
            */
        }
    }

    return 0; 
}
// int __sys_killall(struct pcb_t *caller, struct sc_regs *regs)
// // {
//     char proc_name[100];
//     uint32_t data;
//     uint32_t memrg = regs->a1;

//     // Đọc tên tiến trình từ memory region
//     int i = 0;
//     do {
//         libread(caller, memrg, i, &data);
//         proc_name[i] = (char)data;
//         i++;
//     } while (data != (uint32_t)-1);
//     proc_name[i - 1] = '\0';

//     printf("The procname retrieved from memregionid %d is \"%s\"\n", memrg, proc_name);

//     // Duyệt các hàng đợi tiến trình để xóa
//     for (int prio = 0; prio < MAX_PRIO; prio++) {
//         struct queue_t *q = &caller->mlq_ready_queue[prio];
//         int j = 0;
//         while (j < q->size) {
//             struct pcb_t *p = q->proc[j];

//             if (strcmp(p->path, proc_name) == 0) {
//                 printf("[killall] Terminating PID %d: %s\n", p->pid, p->path);

//                 // Dịch mảng để lấp chỗ trống
//                 for (int k = j + 1; k < q->size; ++k)
//                     q->proc[k - 1] = q->proc[k];

//                     q->size--;
//                     free(p);  // Giải phóng tiến trình
    
//                     continue; // KHÔNG tăng j vì đã dịch phần tử về vị trí j
//                 }
    
//                 j++;
//             }
//         }
    
//         return 0;
//     }