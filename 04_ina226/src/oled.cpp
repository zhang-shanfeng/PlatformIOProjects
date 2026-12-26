#include "oled.h"
#include "config.h"
#include "ina226u.h"
#include <Arduino.h>
#include <INA226.h>
#include <U8g2lib.h>
#include <time.h>

const uint8_t SCREEN_W = 128;                 // 屏幕宽度
const uint8_t SCREEN_H = 64;                  // 屏幕高度
const uint8_t HEADER_H = 16;                  // 头部高度
const uint8_t BODY_H   = SCREEN_H - HEADER_H; // 主体高度
const uint8_t LINE_H   = 16;                  // 行高
const uint8_t X_MARGIN = 2;                   // X 外边距
const uint8_t Y_MARGIN = 2;                   // Y 外边距

// 软件 IIC
// U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2(U8G2_R0,      // 旋转方向 0 度
//                                          OLED_SCL,     // SCL 引脚
//                                          OLED_SDA,     // SDA 引脚
//                                          U8X8_PIN_NONE // 无复位引脚
// );

// 硬件 IIC
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, OLED_SCL, OLED_SDA);

void oled_init() { u8g2.begin(); }

static void header_area(const char *title)
{
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo))
  {
    Serial.println("时间不可用");
    delay(1000);
    return;
  }

  int hour = timeinfo.tm_hour;
  // int second = timeinfo.tm_sec;
  int min = timeinfo.tm_min;

  u8g2.setFont(u8g2_font_9x15B_tr); // 一个较清晰的英文字体
  u8g2.setFontPosTop();             // 将坐标基准设为“文字顶部”
  u8g2.drawStr(0, 0, title);

  u8g2.setFont(u8g2_font_timR12_tr);
  u8g2.setFontPosTop(); // 将坐标基准设为“文字顶部”
  char buf[7];
  snprintf(buf, sizeof(buf), "%02d:%02d", hour, min);
  u8g2.drawStr(SCREEN_W - strlen(buf) * 7 - 1, 0, buf);
}

static void body_area()
{
  float v = fmaxf(ina226_i.getBusVoltage(), 0.0f); // 36.28V
  float c = fmaxf(ina226_i.getCurrent(), 0.0f);    // 5.235A
  float p = v * c;                                 // 120.85W

  char float_buf[10];
  snprintf(float_buf, sizeof(float_buf), "%.2fV", v);
  u8g2.drawStr(X_MARGIN, HEADER_H + Y_MARGIN, float_buf);

  snprintf(float_buf, sizeof(float_buf), "%.3fA", c);
  u8g2.drawStr(SCREEN_W - strlen(float_buf) * 8, HEADER_H + Y_MARGIN, float_buf);

  snprintf(float_buf, sizeof(float_buf), "%.2fW", p);
  u8g2.drawStr(X_MARGIN, HEADER_H + Y_MARGIN * 2 + LINE_H, float_buf);

  u8g2.drawHLine(0, HEADER_H - 1, SCREEN_W - 1);
}

/**************************************************************************************************
 * @brief SSD1306 OLED 任务
 *
 * 常用字体：
 * @note 备注u8g2_font_profont11_tr, u8g2_font_6x12_tr，u8g2_font_9x15_tr
 * @param pvParameters
 * @date 2026-12-24
 *************************************************************************************************/
void oled_task(void *pvParameters)
{
  u8g2.setFont(u8g2_font_9x15B_tr); // 一个较清晰的英文字体
  u8g2.setFontPosTop();             // 将坐标基准设为“文字顶部”
  while (1)
  {
    u8g2.clearBuffer();

    header_area("INA226");
    body_area();

    u8g2.sendBuffer();

    vTaskDelay(pdMS_TO_TICKS(100));
  }
}