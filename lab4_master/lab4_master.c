#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hardware/adc.h"

// da setup
#define SPI_PORT spi0
#define PIN_SCK  18
#define PIN_MOSI 19

#define PIN_CS_PICO 17  
#define PIN_CS_FPGA 21 

// Input pins
#define PIN_DIP 15
#define PIN_POT 26  // ADC0

// LEDs on the master board
const uint LED_PINS[] = {2, 3, 4, 5};

int main() {
    stdio_init_all();

    // Turn on SPI
    spi_init(SPI_PORT, 1000 * 1000);
    gpio_set_function(PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);
    
    // Set both chip select pins as normal  pins and keep them high until we use them
    gpio_init(PIN_CS_PICO); 
    gpio_set_dir(PIN_CS_PICO, GPIO_OUT);
    gpio_put(PIN_CS_PICO, 1); 

    gpio_init(PIN_CS_FPGA); 
    gpio_set_dir(PIN_CS_FPGA, GPIO_OUT);
    gpio_put(PIN_CS_FPGA, 1);

    // Set up the input pins
    gpio_init(PIN_DIP);
    gpio_set_dir(PIN_DIP, GPIO_IN);
    gpio_pull_up(PIN_DIP); // Stays high unless turned on

    adc_init();
    adc_gpio_init(PIN_POT);
    adc_select_input(0); // Use ADC0

    // Set up the local LEDs
    for (int i = 0; i < 4; i++) {
        gpio_init(LED_PINS[i]);
        gpio_set_dir(LED_PINS[i], GPIO_OUT);
    }

    uint16_t frame_data = 0;
    int anim_step = 0;


    while (true) {
        // Get inputs
        bool use_anim_2 = !gpio_get(PIN_DIP); 
        uint16_t pot_val = adc_read();        

        // Set the speed
        uint32_t delay_ms = 100 + ((pot_val * 900) / 4095); 

        // to make the patterns
        if (!use_anim_2) {
            // Pattern 1
            frame_data = (1 << (anim_step % 12));
        } else {
            // Pattern 2
            frame_data = (anim_step % 2 == 0) ? 0xAAA : 0x555; 
        }
        // Split the da the bits 
        uint8_t master_bits = (frame_data >> 8) & 0x0F; // Top 4 bits
        uint8_t fpga_bits   = (frame_data >> 4) & 0x0F; // Middle 4 bits
        uint8_t slave_bits  = (frame_data >> 0) & 0x0F; // Bottom 4 bits

        // Update the LEDs
        for (int i = 0; i < 4; i++) {
            bool bit_val = (master_bits >> i) & 0x01;
            gpio_put(LED_PINS[i], bit_val);
        }

        // Send data to the FPGA
        gpio_put(PIN_CS_FPGA, 0);                     // Set FPGA CS low
        spi_write_blocking(SPI_PORT, &fpga_bits, 1);  // Send the middle 4 bits
        gpio_put(PIN_CS_FPGA, 1);                     // Set FPGA CS high

        // Send data to the Pico
        gpio_put(PIN_CS_PICO, 0);                     // Set Pico CS low
        spi_write_blocking(SPI_PORT, &slave_bits, 1); // Send the bottom 4 bits
        gpio_put(PIN_CS_PICO, 1);                     // Set Pico CS high

        // moving to the next step
        anim_step++;
        sleep_ms(delay_ms);
    }

    return 0;
}