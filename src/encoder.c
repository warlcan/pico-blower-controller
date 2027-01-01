#include "encoder.h"
#include "quadrature_encoder.pio.h"

static const PIO ENC_PIO = pio0;
static const uint ENC_SM = 0;

static int32_t last_raw_count = 0;
static int8_t  encoder_value  = 0;

void encoder_init(uint8_t default_value) {
    pio_add_program_at_offset(ENC_PIO, &quadrature_encoder_program, 0);
    quadrature_encoder_program_init(ENC_PIO, ENC_SM, ENC_PIN_BASE, 2000);
    last_raw_count = quadrature_encoder_get_count(ENC_PIO, ENC_SM);
    encoder_value = default_value;
}

uint8_t encoder_get_value(void) {
    int32_t current_raw = quadrature_encoder_get_count(ENC_PIO, ENC_SM);
    int32_t diff = last_raw_count - current_raw;

    int32_t clicks = diff / 4;

    if (clicks != 0) {
        last_raw_count -= clicks * 4;

        int32_t new_val = encoder_value + clicks;
        if (new_val > 99) new_val = 99;
        if (new_val < 0)  new_val = 0;
        encoder_value = (int8_t)new_val;
    }

    return (uint8_t)encoder_value;
}
