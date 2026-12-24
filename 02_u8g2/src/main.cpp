/**************************************************************************************************
 * @file main.cpp
 * @author zhang-shanfeng (freerealmshn@gmail.com)
 * @brief 在 01_blink 项目基础上添加了 U8G2
 * @version V0.1.0
 * @date 2026-12-24
 *
 * @copyright Copyright (c) 2025 by zhang-shanfeng, All Rights Reserved.
 * @website https://zhang-shanfeng.github.io
 *
 *************************************************************************************************/

#include "buttons.h"
#include "config.h"
#include "oled.h"
#include <Arduino.h>
#include <U8g2lib.h>

static void print_esp32_info() {
  Serial.printf("Chip: %s\n", ESP.getChipModel()); /* 芯片型号 */
  Serial.printf("Flash: %lu bytes\n",
                ESP.getFlashChipSize()); /* Flash 芯片存储大小 */
  Serial.printf("PSRAM: %lu bytes\n", ESP.getPsramSize()); /* PSRAM 存储大小 */
}

// 两个示例任务 myTask 和 led_task
void myTask(void *pvParameters) {
  while (1) {
    Serial.println("Task is running...");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void led_task(void *pvParameters) {
  while (1) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void setup() {
  delay(1000); // some microcontrollers reboot twice
  pinMode(LED_PIN, OUTPUT);

  Serial.begin(115200);
  while (!Serial)
    ; // Wait until Serial is ready - Leonardo/Micro

  oled_init(); // 初始化屏幕
  buttons_init();

  xTaskCreate(myTask,   // 任务函数
              "MyTask", // 任务名称
              4096,     // 堆栈大小
              NULL,     // 传递给任务的参数
              1,        // 优先级
              NULL      // 任务句柄
  );

  // 创建 LED 任务
  xTaskCreatePinnedToCore(led_task, "led_task", 4096, NULL, 1, NULL, 1);
  // 创建 u8g2 任务
  xTaskCreatePinnedToCore(oled_task, "oled_task", 4096, NULL, 1, NULL, 1);

  print_esp32_info(); // 打印 ESP32 的芯片信息
}

void loop() {
  // 用于单独测试ADC按键的ADC值
  // Serial.println(analogRead(ADC_BTN_PIN));
  // delay(100);
  buttons_check();
}
