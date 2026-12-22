#include "GPSSensor.h"
#include <AltSoftSerial.h>

AltSoftSerial gpsSerial;             
GPSSensor gps(gpsSerial, 9600, 1);

uint32_t lastPrintTime = 0;
const uint32_t PRINT_INTERVAL_MS = 1000;

void setup()
{
  Serial.begin(115200);
  gpsSerial.begin(9600);
  gps.begin();

  Serial.println(F("GPS Ready"));
}

void loop()
{
  gps.update();

  uint32_t currentMillis = millis();

  if(currentMillis - lastPrintTime >= PRINT_INTERVAL_MS)
  {
    lastPrintTime = currentMillis;

    Serial.print(F("Fix: "));
    Serial.print(gps.hasValidFix() ? F("YES") : F("NO"));
    Serial.print(F(" | Sats: "));
    Serial.print(gps.getSatellites());

    if(gps.hasValidFix())
    {
      Serial.print(F(" | CordX: "));
      Serial.print(gps.getCordX(), 6);
      Serial.print(F(" | CordY: "));
      Serial.print(gps.getCordY(), 6);
      Serial.print(F(" | Speed: "));
      Serial.print(gps.getSpeedKmph(), 2);
      Serial.print(F(" km/h ("));
      Serial.print(gps.getSpeedMps(), 2);
      Serial.print(F(" m/s)"));
    }

    RTCData rtc = gps.getRealTimeClock();
    if (rtc.isValid())
    {
      Serial.print(F(" | UTC: "));
      Serial.print(rtc.getDay());
      Serial.print('/');
      Serial.print(rtc.getMonth());
      Serial.print('/');
      Serial.print(rtc.getYear());
      Serial.print(' ');
      if (rtc.getHour() < 10) Serial.print('0');
      Serial.print(rtc.getHour());
      Serial.print(':');
      if (rtc.getMinute() < 10) Serial.print('0');
      Serial.print(rtc.getMinute());
      Serial.print(':');
      if (rtc.getSecond() < 10) Serial.print('0');
      Serial.print(rtc.getSecond());
    }

    Serial.println();
  }
}
