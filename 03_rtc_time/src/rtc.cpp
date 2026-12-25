#include "rtc.h"
#include <WiFi.h>
#include <time.h>

// 中国时区：UTC+8，无夏令时
const long GMT_OFFSET     = 8 * 3600;
const int DAYLIGHT_OFFSET = 0;

const char *NTP_SERVERS[]     = {"ntp.aliyun.com", "ntp1.aliyun.com",
                                 "ntp2.aliyun.com"};
const size_t NTP_SERVER_COUNT = sizeof(NTP_SERVERS) / sizeof(NTP_SERVERS[0]);

// 时间戳小于此值说明尚未同步（2001-09-09）
const time_t TIME_VALID_THRESHOLD = 1000000000;

/**
 * 等待 NTP 同步完成
 * @param timeoutMs 总超时时间（毫秒）
 * @return true 同步成功，false 超时失败
 */
static bool waitForNtpSync(uint32_t timeoutMs = 15000)
{
  const uint32_t start       = millis();
  uint32_t interval          = 200; // 首次轮询间隔
  const uint32_t maxInterval = 2000;

  Serial.print("等待 NTP 同步");
  while (millis() - start < timeoutMs)
  {
    if (time(nullptr) >= TIME_VALID_THRESHOLD)
    {
      Serial.println(" 成功");
      return true;
    }
    Serial.print(".");
    delay(interval);
    // 指数退避，避免频繁轮询
    interval = min(interval * 2, maxInterval);
  }
  Serial.println(" 超时失败");
  return false;
}

bool rtc_init()
{
  // 从 NTP 同步时间（阿里云 NTP 服务器）
  configTime(GMT_OFFSET, DAYLIGHT_OFFSET, NTP_SERVERS[0], NTP_SERVERS[1],
             NTP_SERVERS[2]);
  return waitForNtpSync(2000);
}

// void rtc_task(void *pvParameters)
// {

//   while (1)
//   {
//     struct tm timeinfo;
//     if (!getLocalTime(&timeinfo))
//     {
//       Serial.println("时间不可用");
//       delay(1000);
//       return;
//     }

//     char buf[64];
//     strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
//     Serial.println(buf);
//     vTaskDelay(pdMS_TO_TICKS(100));
//   }
// }