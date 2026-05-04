#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"

// SPI and pin setup 
#define SPI_PORT spi0
#define PIN_SCK  18
#define PIN_RX   16 
#define PIN_CS   17

// LEDs on the slave board
const uint LED_PINS[] = {2, 3, 4, 5};

int main() {
    stdio_init_all();

    // Turn on SPI
    spi_init(SPI_PORT, 1000 * 1000);
    spi_set_slave(SPI_PORT, true); 

    // Set the pins for hardware SPI
    gpio_set_function(PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_RX, GPIO_FUNC_SPI);
    
    gpio_set_function(PIN_CS, GPIO_FUNC_SPI); 

    // Setup LEDs
    for (int i = 0; i < 4; i++) {
        gpio_init(LED_PINS[i]);
        gpio_set_dir(LED_PINS[i], GPIO_OUT);
    }

    uint8_t received_data = 0;

    while (true) {
        // pulls CS low and sends a byte
        spi_read_blocking(SPI_PORT, 0, &received_data, 1);

       // just updating and rotting too
        for (int i = 0; i < 4; i++) {
            bool bit_val = (received_data >> i) & 0x01;
            gpio_put(LED_PINS[i], bit_val);
        }
    }

    return 0;
}