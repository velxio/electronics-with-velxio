// Sensors: light on GPIO 34 (L1), temperature on GPIO 35 (T1),
// and pressure from the BMP280 on the I2C bus.
#include <Adafruit_BMP280.h>

const int LIGHT_PIN = 34, TEMP_PIN = 35; // ADC1 pins: they work with Wi-Fi on
const float RL10 = 15000.0, GAMMA = 0.6; // the LDR: ohms at 10 lux, and its slope
const float BETA = 3950.0, T25 = 298.15; // beta, and 25 C in kelvins
Adafruit_BMP280 bmp;                     // at address 0x76
bool bmpOk = false;

void sensorsBegin() {
  analogSetAttenuation(ADC_11db);        // 0 to about 3.1 V, the default
  bmpOk = bmp.begin(0x76);               // false if no chip answers
  if (!bmpOk) Serial.println("No BMP280 at 0x76: check SDA and SCL");
}

float average(int pin) {                 // 16 readings tame the noise
  long sum = 0;
  for (int i = 0; i < 16; i++) sum += analogReadMilliVolts(pin);
  return sum / 16.0;                     // in millivolts
}

void sensorsRead() {
  float v = average(LIGHT_PIN);          // undo the divider, then the law
  float r = 10000.0 * v / (3300.0 - v);  // the LDR, in ohms
  lux = 10.0 * pow(RL10 / r, 1.0 / GAMMA);
  float t = average(TEMP_PIN);           // undo the divider, then beta
  float ratio = t / (3300.0 - t);        // R_NTC / 10 kOhm
  celsius = 1.0 / (1.0 / T25 + log(ratio) / BETA) - 273.15;
  if (bmpOk) hpa = bmp.readPressure() / 100.0;  // pascals to hPa
}
