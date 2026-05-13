/**
 * @file main.cpp
 * @brief ESP32-S3 WS2812 白灯闪烁
 * 
 * GPIO48 连接 WS2812 RGB LED，使用简单的 bit-banging 驱动
 */

#include <Arduino.h>

/* ==================== 配置参数 ==================== */
#define LED_PIN       48
#define BLINK_MS      1000

/* ==================== WS2812 Bit-bang 驱动 ==================== */

static inline void ws2812_write_0(void) {
    gpio_set_level((gpio_num_t)LED_PIN, 1);
    __asm__ __volatile__("nop; nop; nop; nop; nop; nop; nop; nop;"
                         "nop; nop; nop; nop; nop; nop; nop; nop;"
                         "nop; nop; nop; nop;");
    gpio_set_level((gpio_num_t)LED_PIN, 0);
    __asm__ __volatile__("nop; nop; nop; nop; nop; nop; nop; nop;"
                         "nop; nop; nop; nop; nop; nop; nop; nop;"
                         "nop; nop; nop; nop; nop; nop; nop; nop;"
                         "nop; nop; nop; nop; nop; nop; nop; nop;"
                         "nop; nop; nop; nop; nop; nop; nop; nop;");
}

static inline void ws2812_write_1(void) {
    gpio_set_level((gpio_num_t)LED_PIN, 1);
    __asm__ __volatile__("nop; nop; nop; nop; nop; nop; nop; nop;"
                         "nop; nop; nop; nop; nop; nop; nop; nop;"
                         "nop; nop; nop; nop; nop; nop; nop; nop;"
                         "nop; nop; nop; nop; nop; nop; nop; nop;"
                         "nop; nop; nop; nop; nop; nop; nop; nop;"
                         "nop; nop; nop; nop; nop; nop; nop; nop;");
    gpio_set_level((gpio_num_t)LED_PIN, 0);
    __asm__ __volatile__("nop; nop; nop; nop; nop; nop; nop; nop;"
                         "nop; nop; nop; nop; nop; nop; nop; nop;"
                         "nop; nop; nop; nop; nop; nop; nop; nop;");
}

static void ws2812_set_pixel(uint8_t r, uint8_t g, uint8_t b) {
    uint32_t color = ((uint32_t)g << 16) | ((uint32_t)r << 8) | b;
    for (int i = 23; i >= 0; i--) {
        if (color & (1UL << i))
            ws2812_write_1();
        else
            ws2812_write_0();
    }
}

static void ws2812_reset(void) {
    gpio_set_level((gpio_num_t)LED_PIN, 0);
    delayMicroseconds(60);
}

/* ==================== 初始化 ==================== */
void setup() {
    Serial.begin(115200);
    delay(2000);  /* 等待 USB 枚举 */
    
    Serial.println();
    Serial.println("==============================");
    Serial.println("ESP32-S3 WS2812 白灯闪烁 Demo");
    Serial.println("GPIO48 -> WS2812 DATA IN");
    Serial.println("==============================");

    gpio_set_direction((gpio_num_t)LED_PIN, GPIO_MODE_OUTPUT);
    gpio_set_level((gpio_num_t)LED_PIN, 0);
    Serial.println("[OK] GPIO48 初始化完成");
}

/* ==================== 主循环 ==================== */
void loop() {
    /* 白灯亮 */
    ws2812_set_pixel(32, 32, 32);
    ws2812_reset();
    Serial.println("[LED] 白灯亮");
    delay(BLINK_MS);
    
    /* 灭灯 */
    ws2812_set_pixel(0, 0, 0);
    ws2812_reset();
    Serial.println("[LED] 灭");
    delay(BLINK_MS);
}
