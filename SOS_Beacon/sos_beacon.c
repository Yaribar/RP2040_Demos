/*
Yarib Hernandez
*/

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/timer.h"

// LED Built-in GPIO25
#define LED_PIN 25

// SOS Pattern
#define DOT_TIME_MS 2           // 200ms
#define DASH_TIME_MS 6          // 600ms
#define DOT_SPACE_MS 2          // 200ms
#define LETTER_SPACE_MS 6       // 600ms
#define WORD_SPACE_MS 14        // 1400ms

struct repeating_timer timer;

static volatile uint32_t tick_count = 0;

// State Machine
typedef enum {
    IDLE,
    DOT,
    DASH,
    DOT_SPACE,
    LETTER_SPACE,
    WORD_SPACE
} State;

volatile State current_state = IDLE;
State SOS_pattern[] = {DOT, DOT_SPACE, DOT, DOT_SPACE, DOT, LETTER_SPACE,
                       DASH, DOT_SPACE, DASH, DOT_SPACE, DASH, LETTER_SPACE,
                       DOT, DOT_SPACE, DOT, DOT_SPACE, DOT, WORD_SPACE};

volatile uint32_t SOS_pattern_index = 0;

bool timer_callback(struct repeating_timer *t) {
    tick_count++;

    if(SOS_pattern_index < sizeof(SOS_pattern)/sizeof(SOS_pattern[0])){
        current_state = SOS_pattern[SOS_pattern_index];
    }
    else{
        SOS_pattern_index = 0;
    }

    switch(current_state){
        case IDLE:
            break;
        case DOT:
            gpio_put(LED_PIN, 1);
            if(tick_count >= DOT_TIME_MS){
                tick_count = 0;
                SOS_pattern_index++;
            }
            break;
        case DASH:
            gpio_put(LED_PIN, 1);
            if(tick_count >= DASH_TIME_MS){
                tick_count = 0;
                SOS_pattern_index++;
            }
            break;
        case DOT_SPACE:
            gpio_put(LED_PIN, 0);
            if(tick_count >= DOT_SPACE_MS){
                tick_count = 0;
                SOS_pattern_index++;
            }
            break;
        case LETTER_SPACE:
            gpio_put(LED_PIN, 0);
            if(tick_count >= LETTER_SPACE_MS){
                tick_count = 0;
                SOS_pattern_index++;
            }
            break;
        case WORD_SPACE:
            gpio_put(LED_PIN, 0);
            if(tick_count >= WORD_SPACE_MS){
                tick_count = 0;
                SOS_pattern_index++;
            }
            break;
        default:
            break;
    }

    return true;
}

int main() {
    // Initialize the LED pin
    gpio_init(LED_PIN); // Clear any output value.
    // Configure the LED pin as an output
    gpio_set_dir(LED_PIN, GPIO_OUT);

    add_repeating_timer_ms(100, timer_callback, NULL, &timer);

    while(1){

    }
}