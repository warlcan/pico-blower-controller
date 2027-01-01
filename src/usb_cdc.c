#include "usb_cdc.h"

#define USB_CDC_PAYLOAD_SIZE 3
static const uint8_t USB_CDC_SYNC_BYTE       = 0xAA;
static const uint8_t USB_CDC_BIT7_MASK       = 0x80;
static const uint8_t USB_CDC_BIT7_MASK_CLR   = 0x7F;
static const uint8_t USB_CDC_STATE_WAIT_SYNC = 0xFF;

bool usb_cdc_read_data(usb_cdc_data_t *usb_cdc_data) {
    if (!usb_cdc_data) return false;

    static uint8_t rx_buf[USB_CDC_PAYLOAD_SIZE];
    static uint8_t rx_idx = USB_CDC_STATE_WAIT_SYNC;
    int ch;

    while ((ch = getchar_timeout_us(0)) >= 0) {
        if ((uint8_t)ch == USB_CDC_SYNC_BYTE) {
            rx_idx = 0;
            continue;
        }

        if (rx_idx < USB_CDC_PAYLOAD_SIZE) {
            if ((uint8_t)ch & USB_CDC_BIT7_MASK) {
                rx_idx = USB_CDC_STATE_WAIT_SYNC;
                continue;
            }

            rx_buf[rx_idx] = (uint8_t)ch;

            if (rx_idx == USB_CDC_PAYLOAD_SIZE - 1) {
                rx_idx = USB_CDC_STATE_WAIT_SYNC;
                
                uint8_t checksum = (rx_buf[0] ^ rx_buf[1]) & USB_CDC_BIT7_MASK_CLR;
                if (checksum != rx_buf[2]) continue;

                usb_cdc_data->blower_value   = rx_buf[0];
                usb_cdc_data->videocard_temp = rx_buf[1];
                return true;
            }

            rx_idx++;
        }
    }

    return false;
}