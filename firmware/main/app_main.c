
#include <stdio.h>
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "driver/uart.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "io_map.h"

void compat_shell_start(void);

static void init_leds(void){
    if (PIN_LED_LOCAL >= 0) { gpio_set_direction(PIN_LED_LOCAL, GPIO_MODE_OUTPUT); gpio_set_level(PIN_LED_LOCAL, 0); }
    if (PIN_LED_EXT   >= 0) { gpio_set_direction(PIN_LED_EXT,   GPIO_MODE_OUTPUT); gpio_set_level(PIN_LED_EXT,   0); }
}

static void blink_task(void*){
    while (1){
        if (PIN_LED_LOCAL>=0) gpio_set_level(PIN_LED_LOCAL, 1);
        if (PIN_LED_EXT>=0)   gpio_set_level(PIN_LED_EXT, 1);
        vTaskDelay(pdMS_TO_TICKS(250));
        if (PIN_LED_LOCAL>=0) gpio_set_level(PIN_LED_LOCAL, 0);
        if (PIN_LED_EXT>=0)   gpio_set_level(PIN_LED_EXT, 0);
        vTaskDelay(pdMS_TO_TICKS(750));
    }
}

void app_main(void){
    init_leds();
    xTaskCreatePinnedToCore(blink_task, "blink", 2048, NULL, 2, NULL, 0);
    compat_shell_start();
}
