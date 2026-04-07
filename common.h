#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>

#define INITIAL_CAPACITY 12
#define DATA_SIZE 32

typedef enum {
    MODE_SEM = 1,
    MODE_COND = 2
} lab_mode_t;

typedef struct {
    size_t size;
    unsigned char data[DATA_SIZE];
    unsigned int hash;
} message_t;

extern message_t *queue;

extern int capacity;
extern int count;
extern int head;
extern int tail;
extern int running;

extern lab_mode_t mode;

#endif