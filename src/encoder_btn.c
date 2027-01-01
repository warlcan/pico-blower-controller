#include "encoder_btn.h"
#include "hardware/gpio.h"
#include "hardware/sync.h"

static const uint32_t POLL_INTERVAL_MS = 5;

static struct repeating_timer btn_timer;
static volatile bool click_event = false;

static bool timer_callback(struct repeating_timer *t) {
    (void)t;
    static bool is_held = false;
    static uint8_t history = 0xFF; 
    
    history = (history << 1) | gpio_get(ENCODER_BTN_PIN);

    if (history == 0x00 && !is_held) {
        is_held = true;
        click_event = true;
    } 
    else if (history == 0xFF && is_held) {
        is_held = false;
    }

    return true;
}

void encoder_btn_init(void) {
    gpio_init(ENCODER_BTN_PIN); gpio_pull_up(ENCODER_BTN_PIN);
    add_repeating_timer_ms(-POLL_INTERVAL_MS, timer_callback, NULL, &btn_timer);
}

bool encoder_btn_pressed(void) {
    uint32_t irq_status = save_and_disable_interrupts();
    bool event = click_event;
    click_event = false;
    restore_interrupts(irq_status);

    return event;
}
