#include <stdlib.h>
#include <stdio.h>
#include "queue.h"

message_t *queue = NULL;
int capacity = INITIAL_CAPACITY;
int count = 0;
int head = 0;
int tail = 0;

void queue_init() {
    queue = malloc(sizeof(message_t) * capacity);
}

void queue_resize(int new_capacity) {
    message_t *tmp = realloc(queue, sizeof(message_t) * new_capacity);
    if (!tmp) {
        printf("Realloc failed\n");
        return;
    }
    queue = tmp;
    capacity = new_capacity;
}