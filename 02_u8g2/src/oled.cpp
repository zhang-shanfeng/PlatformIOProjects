#include "oled.h"
#include "config.h"
#include <Arduino.h>
#include <U8g2lib.h>

// 软件 IIC
// U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2(U8G2_R0,      // 旋转方向 0 度
//                                          OLED_SCL,     // SCL 引脚
//                                          OLED_SDA,     // SDA 引脚
//                                          U8X8_PIN_NONE // 无复位引脚
// );

// 硬件 IIC
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, OLED_SCL,
                                         OLED_SDA);

void oled_init() { u8g2.begin(); }

/**************************************************************************************************
 * @brief SSD1306 OLED 任务
 *
 * @note 备注
 * @param pvParameters
 * @date 2026-12-24
 *************************************************************************************************/
void oled_task(void *pvParameters) {
  char buf[16];
  char float_buf[24];
  uint32_t count = 0;
  float voltage  = 3.14159f;

  while (1) {
    count++;
    voltage += 0.125f;

    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_6x12_tr); // 一个较清晰的英文字体
    u8g2.setFontPosTop();            // 将坐标基准设为“文字顶部”
    snprintf(buf, sizeof(buf), "Count: %ld", count);
    u8g2.drawStr(0, 1, buf);

    snprintf(float_buf, sizeof(float_buf), "%.2f V", voltage);
    u8g2.drawStr(0, 16, float_buf);
    u8g2.drawLine(0, 15, 127, 15);

    u8g2.drawStr(0, 50, "ESP32-S3");

    u8g2.sendBuffer();

    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}