#include "GPSSensor.h"
//RTCData class

RTCData::RTCData(uint16_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, uint8_t second, bool isValid)
:
  _year(year),
  _month(month),
  _day(day),
  _hour(hour),
  _minute(minute),
  _second(second),
  _isValid(isValid)
{
}

uint16_t RTCData::getYear() const
{
  return _year;
}

uint8_t RTCData::getMonth() const
{
  return _month;
}

uint8_t RTCData::getDay() const
{
  return _day;
}

uint8_t RTCData::getHour() const
{
  return _hour;
}

uint8_t RTCData::getMinute() const
{
  return _minute;
}

uint8_t RTCData::getSecond() const
{
  return _second;
}

bool RTCData::isValid() const
{
  return _isValid;
}


//GPSSensor class

double GPSSensor::getCordX() const
{
  return _cordX;
}

double GPSSensor::getCordY() const
{
  return _cordY;
}

double GPSSensor::getSpeedKmph() const
{
  return _speedKmph;
}
double GPSSensor::getSpeedMps() const
{
  return _speedMps;
}

uint32_t GPSSensor::getSatellites() const
{
  return _satellites;
}
RTCData GPSSensor::getRealTimeClock() const
{
  return _rtc;
}
bool GPSSensor::hasValidFix() const
{
  return _hasFix;
}

GPSSensor::GPSSensor(Stream& serialPort, uint32_t baudRate, uint8_t updateRateHz)
:
  _cordX(0.0),
  _cordY(0.0),
  _speedKmph(0.0),
  _speedMps(0.0),
  _satellites(0),
  _hasFix(false),
  _serial(serialPort),
  _baudRate(baudRate),
  _updateRateHz(updateRateHz)
{
}

void GPSSensor::begin()
{
  while(_serial.available() > 0)
  {
    _serial.read();
  }
}

void GPSSensor::update()
{
  while (_serial.available() > 0)
  {
    _parser.encode( _serial.read());
  }

  if (_parser.location.isValid() && _parser.location.age() < 2000)
  {
    _cordX = _parser.location.lat();
    _cordY = _parser.location.lng();
    _hasFix = true;
  }
  else
  {
    _hasFix = false;
  }

  if (_parser.speed.isValid())
  {
    _speedKmph = _parser.speed.kmph();
    _speedMps  = _parser.speed.mps();
  }

  if (_parser.satellites.isValid())
  {
    _satellites = _parser.satellites.value();
  }

  if (_parser.date.isValid() && _parser.time.isValid())
  {
    _rtc = RTCData(
      _parser.date.year(),
      _parser.date.month(),
      _parser.date.day(),
      _parser.time.hour(),
      _parser.time.minute(),
      _parser.time.second(),
      true
    );
  }

}
 


