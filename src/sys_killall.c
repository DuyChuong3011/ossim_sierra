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
    uint32_t memrg = regs->a1;
    
    /* TODO: Get name of the target proc */
    // 1. Đọc tên tiến trình từ memory region
    int i = 0;
    while (i < 99) {
        libread(caller, memrg, i, &data);
        
        if (data == 0 || data == (uint32_t)-1) {
            break;
        }
        
        proc_name[i] = (char)data;
        i++;
    }
    
    // Đảm bảo an toàn chuỗi
    proc_name[i] = '\0';
    printf("The procname retrieved from memregionid %d is \"%s\"\n", memrg, proc_name);

    // 2. Duyệt các hàng đợi để tìm và tiêu diệt (kill) tiến trình khớp tên proc_name
    for (int prio = 0; prio < MAX_PRIO; prio++) {
        // Lấy hàng đợi tương ứng với mức ưu tiên
        struct queue_t *q = &caller->mlq_ready_queue[prio];
        int j = 0;
        
        // Duyệt hàng đợi q để tìm tiến trình có tên khớp với proc_name
        while (j < q->size) {
            struct pcb_t *p = q->proc[j];
            
            if (strcmp(p->path, proc_name) == 0) {
                printf("[killall] Terminating PID %d: %s\n", p->pid, p->path);
                
                // Dịch trái để lấp vào khoảng trống
                for (int k = j + 1; k < q->size; ++k) {
                    q->proc[k - 1] = q->proc[k];
                }
                q->size--;
                
                // Giải phóng bộ nhớ của PCB
                // free_pcb_memph(p);
                free(p);
                
                continue; 
            }
            j++; 
        }
    }

    return 0; 
}
