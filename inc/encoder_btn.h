#ifndef ENCODER_BTN_H
#define ENCODER_BTN_H

#include "config.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"

void encoder_btn_init(void);
bool encoder_btn_pressed(void);

#endif
