#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include "common.h"
#include "utils.h"

extern pthread_mutex_t mutex;

extern pthread_cond_t cond_prod;  
extern pthread_cond_t cond_cons;

extern sem_t sem_prod;           
extern sem_t sem_cons;

extern int consumer_active;
extern int producer_remaining;
extern int consumer_remaining; 

void* consumer(void* arg) {
    (void)arg;
    while (running) {
        if (mode == MODE_COND) {
            pthread_mutex_lock(&mutex);
            while (consumer_remaining == 0 && running) {
                pthread_cond_wait(&cond_cons, &mutex);
            }
            if (!running) {
                pthread_mutex_unlock(&mutex);
                break;
            }
            while (consumer_remaining > 0 && count > 0) {
                message_t msg = queue[head];
                head = (head + 1) % capacity;
                count--;
                consumer_remaining--;
                if (!verify_message(&msg)) {
                    printf("[CONSUMER] ERROR\n");
                }
                printf("[CONSUMER] count=%d cap=%d\n", count, capacity);
            }
            printf("[CONSUMER] remaining_tasks=%d\n", consumer_remaining);
            if (producer_remaining > 0 && count < capacity) {
                pthread_cond_signal(&cond_prod);
            }
            pthread_mutex_unlock(&mutex);
        } else {
            sem_wait(&sem_cons);
            if (!running) break;
            pthread_mutex_lock(&mutex);
            while (consumer_remaining > 0 && count > 0) {
                message_t msg = queue[head];
                head = (head + 1) % capacity;
                count--;
                consumer_remaining--;
                if (!verify_message(&msg)) {
                    printf("[CONSUMER] ERROR\n");
                }
                printf("[CONSUMER] count=%d cap=%d\n", count, capacity);
            }
            printf("[CONSUMER] remaining_tasks=%d\n", consumer_remaining);
            if (producer_remaining > 0 && count < capacity) {
                sem_post(&sem_prod);
            }
            pthread_mutex_unlock(&mutex);
        }
    }
    return NULL;
}