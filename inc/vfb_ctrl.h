#ifndef VFB_CTRL_H
#define VFB_CTRL_H

#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "config.h"

void pot_write(uint8_t value);
void pot_shutdown(void);
void mcp_init(void);

#endif