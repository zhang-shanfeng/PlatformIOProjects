#include <Arduino.h>
#include <STM32FreeRTOS.h>

const uint8_t LED_PIN = PC13;

void led_task(void *pvParameters) {
  pinMode(LED_PIN, OUTPUT);
  while (1) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void setup() {

  Serial.begin(115200);

  xTaskCreate(led_task, "led_task", 512, NULL, 0, NULL);
  vTaskStartScheduler();
}

void loop() {}