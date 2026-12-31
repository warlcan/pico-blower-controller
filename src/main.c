#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "display.h"
#include "encoder.h"
#include "vfb_ctrl.h"

volatile uint8_t gpu_temp = 0;

uint8_t value = 0;
uint8_t last_value = 0xFF;

void core_1() {
    display_init();
    encoder_init();
    vfb_ctrl_init();

    while (true)
    {
        value = encoder_get_value();
        display_set_number(value);

        if(value != last_value) {
            if (value == 0) vfb_pullup_vref();
            else if (value == 1) vfb_mcp_shutdown();
            else vfb_mcp_write(value);
            last_value = value;
        }
    }
}

int main(){
    stdio_init_all();
    multicore_launch_core1(core_1);
    
    while (true)
    {

    }
}