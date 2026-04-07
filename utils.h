#ifndef UTILS_H
#define UTILS_H

#include "common.h"

void sleep_ms(long ms);
unsigned int compute_hash(message_t *msg);
message_t create_message();
int verify_message(message_t *msg);

#endif