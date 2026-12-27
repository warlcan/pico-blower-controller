#include "pico/stdlib.h"
#include "display.h"
#include "encoder.h"
#include "vfb_ctrl.h"

uint8_t value = 0;

int main(){
    stdio_init_all();
    display_init();
    encoder_init();
    mcp_init();

    while (true)
    {
        value = encoder_get_value();
        display_set_number(value);

        if (value == 0) pot_shutdown();
        else pot_write(value);
    }
}