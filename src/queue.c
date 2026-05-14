#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

int empty(struct queue_t * q) {
        if (q == NULL) return 1;
	return (q->size == 0);
}

// void enqueue(struct queue_t * q, struct pcb_t * proc) {
//         /* TODO: put a new process to queue [q] */
//         if (q->size == MAX_QUEUE_SIZE) {
//                 printf("Queue is full, cannot enqueue process.\n");                
//                 return;
//         }

//         q->proc[q->size++] = proc;
// }

void enqueue(struct queue_t *q, struct pcb_t *proc) {
        if (q->size == MAX_QUEUE_SIZE) {
            printf("Queue is full, cannot enqueue process.\n");
            return;
        }
        // Chèn tiến trình vào đúng vị trí sao cho tiến trình có độ ưu tiên cao nhất ở đầu
        int i;
        for (i = q->size - 1; i >= 0 && q->proc[i]->priority >= proc->priority; i--) {
            q->proc[i + 1] = q->proc[i];  // Di chuyển các tiến trình có độ ưu tiên thấp hơn xuống
        }
        q->proc[i + 1] = proc;  // Đưa tiến trình mới vào đúng vị trí
        q->size++;
    }

struct pcb_t * dequeue(struct queue_t * q) {
        /* TODO: return a pcb whose prioprity is the highest
         * in the queue [q] and remember to remove it from q
         * */
	if (empty(q)) {
                printf("Queue is empty, cannot dequeue process.\n");                
                return NULL;
        }

        struct pcb_t * del_proc = q->proc[0];

        // left-shifting the rest queue
        for(int i = 1; i < q->size; ++i){
                q->proc[i-1] = q->proc[i];
        } 

        q->size--;
        return del_proc;
}

// struct pcb_t* dequeue(struct queue_t *q) {
//         if (empty(q)) {
//             printf("Queue is empty, cannot dequeue process.\n");
//             return NULL;
//         }
    
//         // Tìm tiến trình có độ ưu tiên cao nhất (có priority nhỏ nhất)
//         int highest_priority_index = 0;
//         for (int i = 1; i < q->size; ++i) {
//             if (q->proc[i]->priority < q->proc[highest_priority_index]->priority) {  // Tiến trình có priority thấp nhất
//                 highest_priority_index = i;
//             }
//         }
    
//         // Lấy tiến trình có độ ưu tiên cao nhất
//         struct pcb_t *del_proc = q->proc[highest_priority_index];
    
//         // Di chuyển các phần tử còn lại trong hàng đợi lên
//         for (int i = highest_priority_index; i < q->size - 1; ++i) {
//             q->proc[i] = q->proc[i + 1];
//         }
    
//         q->size--;  // Giảm kích thước hàng đợi
//         return del_proc;
//     }
