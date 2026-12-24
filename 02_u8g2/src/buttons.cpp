#include "buttons.h"
#include "config.h"
#include <AceButton.h>
#include <Arduino.h>
using namespace ace_button;

// 函数声明
AceButton button(USER_BTN_PIN);
void checkButtons();
static void handleEvent(AceButton *, uint8_t, uint8_t);
static void handleAdcEvent(AceButton *button, uint8_t eventType,
                           uint8_t buttonState);

// 创建8个按钮
static const uint8_t NUM_BUTTONS = 8;
static AceButton b0(nullptr, 0);
static AceButton b1(nullptr, 1);
static AceButton b2(nullptr, 2);
static AceButton b3(nullptr, 3);
static AceButton b4(nullptr, 4);
static AceButton b5(nullptr, 5);
static AceButton b6(nullptr, 6);
static AceButton b7(nullptr, 7);
static AceButton *const BUTTONS[NUM_BUTTONS] = {
    &b0, &b1, &b2, &b3, &b4, &b5, &b6, &b7,
};

static const uint8_t NUM_LEVELS = NUM_BUTTONS + 1;
// 上拉电阻为 10K，实测ADC值：669,936,1215, 1568,1935,2335,2676,3030
static const uint16_t LEVELS[NUM_LEVELS] = {
    669,  // virtualPin 0: SW8  (2.2K)
    936,  // virtualPin 1: SW9  (3.3K)
    1215, // virtualPin 2: SW10 (4.7K)
    1568, // virtualPin 3: SW11 (6.8K)
    1935, // virtualPin 4: SW12 (10K)
    2335, // virtualPin 5: SW13 (15K)
    2676, // virtualPin 6: SW14 (22K)
    3030, // virtualPin 7: SW15 (33K)
    4095  // virtualPin 8: 空闲状态（无按键）
};

static LadderButtonConfig buttonConfig(ADC_BTN_PIN, NUM_LEVELS, LEVELS,
                                       NUM_BUTTONS, BUTTONS);

void buttons_init() {
  /* 核心板普通按键添加事件函数 */
  button.setEventHandler(handleEvent);

  /* buttonConfig ADC 按键配置 */
  buttonConfig.setEventHandler(handleAdcEvent);
  buttonConfig.setFeature(ButtonConfig::kFeatureClick);
  buttonConfig.setFeature(ButtonConfig::kFeatureDoubleClick);
  buttonConfig.setFeature(ButtonConfig::kFeatureLongPress);
  buttonConfig.setFeature(ButtonConfig::kFeatureRepeatPress);
}

/**************************************************************************************************
 * @brief 检查时间到了指定时间间隔才 check()
 *
 * @note
 * @date 2026-12-24
 *************************************************************************************************/
void buttons_check() {
  static unsigned long prev = millis();
  unsigned long now         = millis();
  if (now - prev > 5) {
    button.check();
    buttonConfig.checkButtons();
    prev = now;
  }
}

/**************************************************************************************************
 * @brief 核心板普通按键（io按键）的事件处理函数
 *
 * @note 备注
 * @param eventType
 * @date 2026-12-24
 *************************************************************************************************/
static void handleEvent(AceButton *, uint8_t eventType, uint8_t) {
  switch (eventType) {
  case AceButton::kEventPressed:
    Serial.println("按键按下");
    break;
  case AceButton::kEventReleased:
    Serial.println("按键松开");
    break;

  default:
    break;
  }
}

/**************************************************************************************************
 * @brief ADC 按键的事件处理函数
 *
 * @note 备注
 * @param button
 * @param eventType
 * @param buttonState
 * @date 2026-12-24
 *************************************************************************************************/
static void handleAdcEvent(AceButton *button, uint8_t eventType,
                           uint8_t buttonState) {
  // Print out a message for all events.
  Serial.print(F("handleAdcEvent(): "));
  Serial.print(F("virtualPin: "));
  Serial.print(button->getPin());
  Serial.print(F("; eventType: "));
  Serial.print(eventType);
  // Serial.print(F("; Adc Value: "));
  // Serial.print(analogRead(ADC_BTN_PIN));
  Serial.print(F("; buttonState: "));
  Serial.println(buttonState);
}