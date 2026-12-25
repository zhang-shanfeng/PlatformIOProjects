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

#include "buttons.h"
#include "config.h"
#include "ina226u.h"
#include "oled.h"
#include "rtc.h"
#include <Arduino.h>
#include <U8g2lib.h>
#include <WiFi.h>

const char *WIFI_SSID = "zhang";
const char *WIFI_PASS = "sandz160801";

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

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("连接 WiFi");
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" 已连接");

  if (!rtc_init())
  {
    Serial.println("NTP 同步失败，请检查网络/DNS/UDP123");
  }

  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);

  pinMode(LED_PIN, OUTPUT);

  oled_init(); // 初始化屏幕
  buttons_init();
  ina226u_init();

  // 创建 LED 任务
  xTaskCreatePinnedToCore(led_task, "led_task", 4096, NULL, 1, NULL, 1);
  // 创建 u8g2 任务
  xTaskCreatePinnedToCore(oled_task, "oled_task", 4096, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(rtc_task, "rtc_task", 4096, NULL, 1, NULL, 1);

  print_esp32_info(); // 打印 ESP32 的芯片信息
}

void loop()
{
  // 用于单独测试ADC按键的ADC值
  // Serial.println(analogRead(ADC_BTN_PIN));
  // delay(100);
  buttons_check();
}
