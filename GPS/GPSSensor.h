#ifndef GPS_SENSOR_H
#define GPS_SENSOR_H

#include <Arduino.h>
#include <TinyGPS++.h>

class RTCData
{
  private:
    uint16_t _year; 
    uint8_t _month;
    uint8_t _day;
    uint8_t _hour;
    uint8_t _minute;
    uint8_t _second;
    bool _isValid;

  public:
    RTCData(uint16_t year = 0, uint8_t month = 0, uint8_t day = 0, uint8_t hour = 0, uint8_t minute = 0, uint8_t second = 0, bool isValid  = false);

    uint16_t getYear() const;
    uint8_t getMonth() const;
    uint8_t getDay() const;
    uint8_t getHour() const;
    uint8_t getMinute() const;
    uint8_t getSecond() const;
    bool isValid() const;
};

class GPSSensor
{
  private:
    double _cordX;
    double _cordY;
    double _speedKmph;
    double _speedMps; 
    uint32_t _satellites; 
    RTCData _rtc;
    bool _hasFix; 

    Stream& _serial; 
    uint32_t _baudRate; 
    uint8_t _updateRateHz; 
    TinyGPSPlus _parser; 

  public:
    double getCordX() const; 
    double getCordY() const; 
    double getSpeedKmph() const;
    double getSpeedMps() const; 
    uint32_t getSatellites() const;
    RTCData getRealTimeClock() const; 
    bool hasValidFix() const;

    GPSSensor(Stream& serialPort, uint32_t baudRate = 9600, uint8_t updateRateHz = 1);

    void begin();
    void update();
  };



#endif
