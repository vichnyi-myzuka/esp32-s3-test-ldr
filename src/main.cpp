#include <Arduino.h>

constexpr int LDR_PIN = 1;
constexpr int ADC_MAX = 4095;
constexpr float VOLTAGE_MAX = 3.3f;

float getDifference(float voltage, float millivolts)
{
  float voltageMillivolts = voltage * 1000.0f;
  return voltageMillivolts - millivolts;
}

void setup()
{
  Serial.begin(115200);
  analogReadResolution(12);
}

void loop()
{
  const int raw = analogRead(LDR_PIN);
  const float millivolts = analogReadMilliVolts(LDR_PIN);
  const float voltage = static_cast<float>(raw) / static_cast<float>(ADC_MAX) * VOLTAGE_MAX;

  Serial.printf("LDR (GPIO%d): raw=%d voltage=%.2fV, millivolts=%.2f mV, difference=%.2f mV\n", LDR_PIN, raw, voltage, millivolts, getDifference(voltage, millivolts));
  delay(100);
}
