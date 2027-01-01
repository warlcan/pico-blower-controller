#include "pico/stdlib.h"
#include "display.h"
#include "encoder.h"
#include "vfb_ctrl.h"
#include "usb_cdc.h"
#include "encoder_btn.h"

static const uint8_t DEFAULT_VALUE = 1; 
static const uint8_t VIDEOCARD_CRITICAL_TEMP = 75;
static const uint8_t BLOWER_MAX_VALUE = 99;
static const uint32_t USB_TIMEOUT_MS = 3000;

int main() {
    stdio_init_all();
    display_init();
    encoder_init(DEFAULT_VALUE);
    vfb_ctrl_init();
    encoder_btn_init();
    
    static uint8_t value = 0;
    static uint8_t last_value = 0xFF;
    static bool auto_mode = false;
    static usb_cdc_data_t usb_data = {0};
    static uint32_t last_rx_ms = 0;
    static bool usb_online = false;

    while (true) {
        uint32_t now_ms = to_ms_since_boot(get_absolute_time());
        if (usb_cdc_read_data(&usb_data)) {
            last_rx_ms = now_ms;
            usb_online = true;
        } else if (usb_online && (now_ms - last_rx_ms > USB_TIMEOUT_MS)) {
            usb_online = false;
        }
        
        if (encoder_btn_pressed()) {
            auto_mode = !auto_mode;
        }

        if (auto_mode) {
            if (!usb_online) {
                auto_mode = false;
            }
            else if (usb_data.videocard_temp >= VIDEOCARD_CRITICAL_TEMP) {
                value = BLOWER_MAX_VALUE; 
            }
            else {
                value = usb_data.blower_value;
            }
        } else {
            if (value > BLOWER_MAX_VALUE) value = BLOWER_MAX_VALUE;
            value = encoder_get_value();
        }

        if(value != last_value) {
            display_set_number(value);
            if (value == 0) vfb_pullup_vref();
            else if (value == 1) vfb_mcp_shutdown();
            else vfb_mcp_write(value);
            last_value = value;
        }
    }
}