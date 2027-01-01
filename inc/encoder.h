#ifndef ENCODER_H
#define ENCODER_H

#include "pico/stdlib.h"
#include "config.h"

void encoder_init(uint8_t default_value);
uint8_t encoder_get_value(void);

#endif