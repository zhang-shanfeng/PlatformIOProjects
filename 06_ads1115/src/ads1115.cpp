#include "common.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <Adafruit_ADS1X15.h>
#include <Arduino.h>

Adafruit_ADS1115 ads; /* Use this for the 16-bit version */
// Adafruit_ADS1015 ads; /* Use this for the 12-bit version */

// A1308 灵敏度 (mV/Gs)，datasheet 典型值 1.3
const float SENSITIVITY_MV_PER_GS = 1.3f;

// ADS1115 在 GAIN_TWOTHIRDS 下每 LSB = 0.1875 mV
const float LSB_MV = 0.1875f;

// 零点电压（上电校准时确定，单位 mV）
float zeroVoltage_mV = 2500.0f;

const int SAMPLE_COUNT = 16; // 从 16 提到 64
const int CALIB_GROUPS = 16; // 校准采 16 组

// ------------------------------------------------------------
// 读取一次电压（单位 mV），带平均。只能在该任务内调用
// ------------------------------------------------------------
static float readVoltage_mV()
{
  int32_t sum = 0;
  for (int i = 0; i < SAMPLE_COUNT; i++)
  {
    sum += ads.getLastConversionResults();
    vTaskDelay(pdMS_TO_TICKS(2));
  }
  return ((float)sum / SAMPLE_COUNT) * LSB_MV;
}

// ------------------------------------------------------------
// 上电零点校准：要求在无磁场环境下执行
// ------------------------------------------------------------
static void calibrateZero()
{
  Serial.println("Calibrating zero field... keep magnet away!");
  vTaskDelay(pdMS_TO_TICKS(2000)); // 上电稳定久一点

  float sum = 0;
  for (int g = 0; g < CALIB_GROUPS; g++)
  {
    sum += readVoltage_mV();
    vTaskDelay(pdMS_TO_TICKS(20));
  }
  zeroVoltage_mV = sum / CALIB_GROUPS;

  Serial.print("Zero voltage = ");
  Serial.print(zeroVoltage_mV, 3);
  Serial.println(" mV");
}

void ads1115_init()
{

  // The ADC input range (or gain) can be changed via the following
  // functions, but be careful never to exceed VDD +0.3V max, or to
  // exceed the upper and lower limits if you adjust the input range!
  //                                                                ADS1015  ADS1115
  //                                                                -------  -------
  // ads.setGain(GAIN_TWOTHIRDS);  // 2/3x gain +/- 6.144V  1 bit = 3mV      0.1875mV (default)
  // ads.setGain(GAIN_ONE);        // 1x gain   +/- 4.096V  1 bit = 2mV      0.125mV
  // ads.setGain(GAIN_TWO);        // 2x gain   +/- 2.048V  1 bit = 1mV      0.0625mV
  // ads.setGain(GAIN_FOUR);       // 4x gain   +/- 1.024V  1 bit = 0.5mV    0.03125mV
  // ads.setGain(GAIN_EIGHT);      // 8x gain   +/- 0.512V  1 bit = 0.25mV   0.015625mV
  // ads.setGain(GAIN_SIXTEEN);    // 16x gain  +/- 0.256V  1 bit = 0.125mV  0.0078125mV

  if (!ads.begin()) // 默认地址为 0x48 Wire
  {
    Serial.println("Failed to initialize ADS.");
    while (1)
    {
      vTaskDelay(pdMS_TO_TICKS(1000));
    }
  }

  ads.setGain(GAIN_TWOTHIRDS); // ±6.144V 量程
  // 启动连续转换，通道 AIN3 单端（MUX = SINGLE_3）
  ads.startADCReading(ADS1X15_REG_CONFIG_MUX_SINGLE_3, /*continuous=*/true);

  // 等待第一次转换完成（连续模式下首次转换仍需时间）
  vTaskDelay(pdMS_TO_TICKS(20));

  calibrateZero();
}

void ads1115_task(void *pvParameters)
{
  ads1115_init();

  GaussData_t data;
  while (1)
  {
    // float v_mV     = readVoltage_mV();
    // float delta_mV = v_mV - zeroVoltage_mV;
    // float gauss    = delta_mV / SENSITIVITY_MV_PER_GS;

    // Serial.print("V = ");
    // Serial.print(v_mV, 2);
    // Serial.print(" mV | B = ");
    // Serial.print(gauss, 2);
    // Serial.println(" Gs");
    // vTaskDelay(pdMS_TO_TICKS(200));

    float v_mV      = readVoltage_mV();
    data.voltage_mV = v_mV;
    data.gauss      = (v_mV - zeroVoltage_mV) / SENSITIVITY_MV_PER_GS;

    // 覆盖写入，只保留最新值
    xQueueOverwrite(gaussQueue, &data);
    vTaskDelay(pdMS_TO_TICKS(50));
  }
}
