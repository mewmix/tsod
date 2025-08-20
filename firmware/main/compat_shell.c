
#include <stdio.h>
#include <string.h>
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "driver/uart.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "io_map.h"

#define UARTN UART_NUM_0
#define BAUD 115200

static int test_mode = 0;
static int fan_pct = 0;
static int ssr_on = 0;

static void fan_apply(void){
    // set 25 kHz PWM on PIN_FAN_PWM; duty by fan_pct
    if (PIN_FAN_PWM < 0) return;
    ledc_timer_config_t t={.speed_mode=LEDC_HIGH_SPEED_MODE,.duty_resolution=LEDC_TIMER_10_BIT,.timer_num=LEDC_TIMER_0,.freq_hz=25000,.clk_cfg=LEDC_AUTO_CLK};
    ledc_timer_config(&t);
    ledc_channel_config_t c={.gpio_num=PIN_FAN_PWM,.speed_mode=LEDC_HIGH_SPEED_MODE,.channel=LEDC_CHANNEL_0,.timer_sel=LEDC_TIMER_0,.duty=0,.hpoint=0};
    ledc_channel_config(&c);
    int duty = (fan_pct<0?0:fan_pct>100?100:fan_pct) * 1023 / 100;
    ledc_set_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_0, duty);
    ledc_update_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_0);
}

static void print_status(void){
    printf("%s, Fan: %d%%, CtrlV: %.2fV, Temp: %.1fC, HVPS_FB:%d, OPT_IN:%d\n",
        ssr_on? "HVPS ON":"HVPS OFF",
        fan_pct,
        3.45, // placeholder until analog loop wired
        25.0, // placeholder until thermistor wired
        (PIN_HVPS_FB>=0)?gpio_get_level(PIN_HVPS_FB):0,
        (PIN_OPT_IN>=0)?gpio_get_level(PIN_OPT_IN):0);
}

static void status_task(void*){
    while(1){
        vTaskDelay(pdMS_TO_TICKS(2000));
        if(test_mode) print_status();
    }
}

void compat_shell_start(void){
    // Test plug detect (assume plug pulls low)
    if (PIN_TEST_PLUG >= 0){
        gpio_set_direction(PIN_TEST_PLUG, GPIO_MODE_INPUT);
        gpio_pullup_en(PIN_TEST_PLUG);
        test_mode = (gpio_get_level(PIN_TEST_PLUG)==0);
    }

    uart_config_t cfg = {.baud_rate=BAUD,.data_bits=UART_DATA_8_BITS,.parity=UART_PARITY_DISABLE,.stop_bits=UART_STOP_BITS_1,.flow_ctrl=UART_HW_FLOWCTRL_DISABLE};
    uart_driver_install(UARTN, 2048, 0, 0, NULL, 0);
    uart_param_config(UARTN, &cfg);

    if (PIN_SSR_OUT>=0){ gpio_set_direction(PIN_SSR_OUT, GPIO_MODE_OUTPUT); gpio_set_level(PIN_SSR_OUT, 0); }
    if (PIN_HVPS_FB>=0){ gpio_set_direction(PIN_HVPS_FB, GPIO_MODE_INPUT); }
    if (PIN_OPT_IN>=0){  gpio_set_direction(PIN_OPT_IN,  GPIO_MODE_INPUT); }

    fan_apply();

    if (test_mode){
        printf("TEST MODE IS DETECTED!\n");
        printf("Accept Commands\n");
        xTaskCreatePinnedToCore(status_task, "status", 2048, NULL, 3, NULL, 0);
    } else {
        printf("Ready. cmds: i,h,(,)\n");
    }

    // simple single-char loop
    while (1){
        uint8_t b;
        int n = uart_read_bytes(UARTN, &b, 1, pdMS_TO_TICKS(50));
        if (!n) continue;
        if (b=='i'){
            print_status();
        } else if (b=='('){
            fan_pct -= 5; if (fan_pct<0) fan_pct=0; fan_apply(); print_status();
        } else if (b==')'){
            fan_pct += 5; if (fan_pct>100) fan_pct=100; fan_apply(); print_status();
        } else if (b=='h'){
            ssr_on = !ssr_on;
            if (PIN_SSR_OUT>=0) gpio_set_level(PIN_SSR_OUT, ssr_on?1:0);
            if (!ssr_on) printf("HVPS is turned OFF\n");
            else         printf("HVPS ON ...\n"); // you can add a 30s timer in real impl
            print_status();
        }
    }
}
