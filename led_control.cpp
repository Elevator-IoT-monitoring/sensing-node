#include "led_control.h"

/**
 * Function for controlling the LEDs via the shift register
 * Each bit in 'leds' corresponds to one LED (0 = off, 1 = on).
 *  */ 
void diodes(uint8_t leds) {
   for (int led = 0; led < 8; led++) {
        digitalWrite(LED_SHCP_IO, LOW);
        (leds & (1 << led)) ? digitalWrite(LED_SDA_IO, HIGH)
                           : digitalWrite(LED_SDA_IO, LOW);
        delayMicroseconds(1);
        digitalWrite(LED_SHCP_IO, HIGH);
        delayMicroseconds(1);
    }

    digitalWrite(LED_SHCP_IO, LOW);
    digitalWrite(LED_SDA_IO, LOW);
    digitalWrite(LED_STCP_IO, HIGH);
    delayMicroseconds(1);
    digitalWrite(LED_SHCP_IO, HIGH);
    digitalWrite(LED_STCP_IO, LOW);
}
