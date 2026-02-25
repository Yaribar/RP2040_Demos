/*
Yarib Hernandez
*/

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/timer.h"

// LED Built-in GPIO25
#define LED_PIN 25

struct repeating_timer timer;

static volatile uint32_t tick_count = 0;

volatile uint8_t delay_divisor = 1;

bool timer_callback(struct repeating_timer *t) {
    
    if(tick_count < (10 / delay_divisor) )
    {
        tick_count++;
    }
    else
    {   
        gpio_put(LED_PIN, !gpio_get(LED_PIN)) ;
        tick_count = 0;
    }

    return true;
}

int main() {
    // Initialize the LED pin
    gpio_init(LED_PIN); // Clear any output value.
    // Configure the LED pin as an output
    gpio_set_dir(LED_PIN, GPIO_OUT);

    stdio_init_all(); 

    add_repeating_timer_ms(100, timer_callback, NULL, &timer);

    while (true) {
        // Espera un carácter por 500,000 microsegundos (0.5 segundos)
        int c = getchar_timeout_us(500000);

        if (c == PICO_ERROR_TIMEOUT) {
            printf("No presionaste nada... sigo esperando\n");
        } else if(c >= '1' && c <= '9'){
            printf("Speed updated: %c\n", (char)c);
            delay_divisor = c - '0';
        } else
        {
            printf("Recibí el carácter: %c\n", (char)c);
        }
    }
}