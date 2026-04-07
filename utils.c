#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "utils.h"

void sleep_ms(long ms) {
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000;
    nanosleep(&ts, NULL);
}

unsigned int compute_hash(message_t *msg) {
    unsigned int h = 0;
    for (size_t i = 0; i < msg->size; i++) {
        h = h * 31 + msg->data[i];
    }
    return h;
}

message_t create_message() {
    message_t msg;
    msg.size = rand() % DATA_SIZE + 1;
    for (size_t i = 0; i < msg.size; i++) {
        msg.data[i] = rand() % 256;
    }
    msg.hash = compute_hash(&msg);
    return msg;
}

int verify_message(message_t *msg) {
    return msg->hash == compute_hash(msg);
}