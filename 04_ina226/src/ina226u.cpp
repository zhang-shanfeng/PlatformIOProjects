#include "ina226u.h"
#include "config.h"

INA226 ina226_i(0x40, &Wire1);

void ina226u_init()
{
  Wire1.begin(INA226_SDA, INA226_SCL);
  if (!ina226_i.begin())
  {
    Serial.println("could not connect. Fix and Reboot");
  }

  ina226_i.setMaxCurrentShunt(8.0f, 0.0102f);
}