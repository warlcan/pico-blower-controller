#ifndef USB_CDC_H
#define USB_CDC_H

#include "pico/stdlib.h"

typedef struct {
    uint8_t blower_value;
    uint8_t videocard_temp;
} usb_cdc_data_t;

bool usb_cdc_read_data(usb_cdc_data_t *usb_cdc_data);

#endif