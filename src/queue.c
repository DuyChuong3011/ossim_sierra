#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

int empty(struct queue_t * q) {
        if (q == NULL) return 1;
	return (q->size == 0);
}

void enqueue(struct queue_t *q, struct pcb_t *proc) {
        if (q->size == MAX_QUEUE_SIZE) {
            printf("Queue is full, cannot enqueue process.\n");
            return;
        }

        q->proc[q->size++] = proc;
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

