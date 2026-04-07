#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include "common.h"
#include "utils.h"

extern pthread_mutex_t mutex;
extern pthread_cond_t cond_prod;
extern sem_t sem_prod;

extern int producer_active;
extern int producer_remaining; 

void* producer(void* arg) {
    (void)arg;
    while (running) {
        if (mode == MODE_COND) {
            pthread_mutex_lock(&mutex);
            while (producer_remaining == 0 && running) {
                pthread_cond_wait(&cond_prod, &mutex);
            }
            if (!running) {
                pthread_mutex_unlock(&mutex);
                break;
            }
            int to_produce = (producer_remaining < (capacity - count)) ? producer_remaining : (capacity - count);
            for (int i = 0; i < to_produce; i++) {
                message_t msg = create_message();
                queue[tail] = msg;
                tail = (tail + 1) % capacity;
                count++;
                producer_remaining--;
                printf("[PRODUCER] count=%d cap=%d remaining=%d\n", count, capacity, producer_remaining);
            }
            pthread_mutex_unlock(&mutex);
        } else {
            sem_wait(&sem_prod);
            if (!running) break;
            pthread_mutex_lock(&mutex);
            int to_produce = (producer_remaining < (capacity - count)) ? producer_remaining : (capacity - count);
            for (int i = 0; i < to_produce; i++) {
                message_t msg = create_message();
                queue[tail] = msg;
                tail = (tail + 1) % capacity;
                count++;
                producer_remaining--;
                printf("[PRODUCER] count=%d cap=%d remaining=%d\n", count, capacity, producer_remaining);
            }
            pthread_mutex_unlock(&mutex);
        }
    }
    return NULL;
}