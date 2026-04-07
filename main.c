#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#include "common.h"
#include "queue.h"
#include "producer.h"
#include "consumer.h"


lab_mode_t mode;
int running = 1;

extern message_t *queue;
extern int capacity;
extern int count;
extern int head;
extern int tail;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

pthread_cond_t cond_prod = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_cons = PTHREAD_COND_INITIALIZER;

sem_t sem_prod;
sem_t sem_cons;

int producer_remaining = 0;
int consumer_remaining = 0;

void print_menu() {
    printf("Controls:\n");
    printf("+ : producer adds 10 messages\n");
    printf("- : consumer removes 10 messages\n");
    printf("> : increase capacity\n");
    printf("< : decrease capacity\n");
    printf("s : show state\n");
    printf("q : quit\n");
    printf("------------------------\n");
}

void handle_input() {
    char ch;
    while ((ch = getchar())) {
        if (ch == '+') {
            pthread_mutex_lock(&mutex);
            producer_remaining += 10;
            printf("[CMD] producer +10 (pending=%d)\n", producer_remaining);
            if (mode == MODE_COND) {
                pthread_cond_signal(&cond_prod);
            }
            pthread_mutex_unlock(&mutex);
            if (mode == MODE_SEM) {
                sem_post(&sem_prod);
            }
        } else if (ch == '-') {
            pthread_mutex_lock(&mutex);
            consumer_remaining += 10;
            printf("[CMD] consumer +10 (pending=%d)\n", consumer_remaining);
            if (mode == MODE_COND) {
                pthread_cond_signal(&cond_cons);
            }
            pthread_mutex_unlock(&mutex);
            if (mode == MODE_SEM) {
                sem_post(&sem_cons);
            }
        } else if (ch == '>') {
            pthread_mutex_lock(&mutex);
            queue_resize(capacity + 1);
            printf("[CMD] capacity increased -> %d\n", capacity);
            if (mode == MODE_COND) {
                pthread_cond_signal(&cond_prod);
            } else {
                sem_post(&sem_prod);
            }
            pthread_mutex_unlock(&mutex);
        } else if (ch == '<') {
            pthread_mutex_lock(&mutex);
            if (capacity > 1 && capacity > count) {
                queue_resize(capacity - 1);
                printf("[CMD] capacity decreased -> %d\n", capacity);
            } else {
                printf("[CMD] cannot decrease (count=%d)\n", count);
            }
            pthread_mutex_unlock(&mutex);
        } else if (ch == 's') {
            pthread_mutex_lock(&mutex);
            printf("[STATE] count=%d capacity=%d\n", count, capacity);
            printf("[STATE] producer_pending=%d consumer_pending=%d\n", producer_remaining, consumer_remaining);
            pthread_mutex_unlock(&mutex);
        } else if (ch == 'q') {
            pthread_mutex_lock(&mutex);
            running = 0;
            if (mode == MODE_COND) {
                pthread_cond_broadcast(&cond_prod);
                pthread_cond_broadcast(&cond_cons);
            }
            pthread_mutex_unlock(&mutex);
            if (mode == MODE_SEM) {
                sem_post(&sem_prod);
                sem_post(&sem_cons);
            }
            break;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <1=sem | 2=cond>\n", argv[0]);
        return 1;
    }
    mode = atoi(argv[1]);
    srand(time(NULL));
    queue_init();
    if (mode == MODE_SEM) {
        sem_init(&sem_prod, 0, 0);
        sem_init(&sem_cons, 0, 0);
    }
    pthread_t prod, cons;
    pthread_create(&prod, NULL, producer, NULL);
    pthread_create(&cons, NULL, consumer, NULL);
    print_menu();
    handle_input();
    pthread_join(prod, NULL);
    pthread_join(cons, NULL);
    if (mode == MODE_SEM) {
        sem_destroy(&sem_prod);
        sem_destroy(&sem_cons);
    }
    pthread_mutex_destroy(&mutex);
    free(queue);
    return 0;
}