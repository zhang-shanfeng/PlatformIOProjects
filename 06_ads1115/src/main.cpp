/**************************************************************************************************
 * @file main.cpp
 * @author zhang-shanfeng (freerealmshn@gmail.com)
 * @brief 在 01_blink 项目基础上添加了 U8G2，并把 main.cpp 拆分为了多个文件。
 * @version V0.1.0
 * @date 2026-12-24
 *
 * @copyright Copyright (c) 2025 by zhang-shanfeng, All Rights Reserved.
 * @website https://zhang-shanfeng.github.io
 *
 *************************************************************************************************/

#include "ads1115.h"
#include "buttons.h"
#include "common.h"
#include "config.h"
#include "oled.h"
#include "rtc.h"
#include <Arduino.h>
#include <U8g2lib.h>
#include <WiFiManager.h>

QueueHandle_t gaussQueue = NULL;

static void print_esp32_info()
{
  Serial.printf("Chip: %s\n", ESP.getChipModel());             /* 芯片型号 */
  Serial.printf("Flash: %lu bytes\n", ESP.getFlashChipSize()); /* Flash 芯片存储大小 */
  Serial.printf("PSRAM: %lu bytes\n", ESP.getPsramSize());     /* PSRAM 存储大小 */
}

void led_task(void *pvParameters)
{
  while (1)
  {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void setup()
{
  delay(1000); // some microcontrollers reboot twice
  Serial.begin(115200);
  while (!Serial)
    ; // Wait until Serial is ready - Leonardo/Micro

  WiFiManager wifiManager;
  wifiManager.autoConnect("ESP32_ZSF", "zsf123456");

  if (!rtc_init())
  {
    Serial.println("NTP 同步失败，请检查网络/DNS/UDP123");
  }

  pinMode(LED_PIN, OUTPUT);

  oled_init(); // 初始化屏幕
  buttons_init();

  gaussQueue = xQueueCreate(1, sizeof(GaussData_t)); // 长度 1，只保留最新值

  // 创建 LED 任务
  xTaskCreatePinnedToCore(led_task, "led_task", 4096, NULL, 1, NULL, 1);
  // 创建 u8g2 任务
  xTaskCreatePinnedToCore(oled_task, "oled_task", 4096, NULL, 1, NULL, 1);
  // xTaskCreatePinnedToCore(rtc_task, "rtc_task", 4096, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(ads1115_task, "ads1115_task", 4096, NULL, 1, NULL, 1);

  print_esp32_info(); // 打印 ESP32 的芯片信息
}

void loop()
{
  // 用于单独测试ADC按键的ADC值
  // Serial.println(analogRead(ADC_BTN_PIN));
  // delay(100);
  buttons_check();
}
