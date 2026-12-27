#ifndef VFB_CTRL_H
#define VFB_CTRL_H

#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "config.h"

void vfb_ctrl_init(void);
void vfb_pullup_vref(void);
void vfb_mcp_shutdown(void);
void vfb_mcp_write(uint8_t value);

#endif