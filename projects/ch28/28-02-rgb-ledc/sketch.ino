// RGB LED with LEDC: the hue turns once around the color wheel.
const int PINS[3] = {16, 17, 18};  // red, green, blue
const int FREQ = 5000;             // PWM frequency, in hertz
const int BITS = 8;                // duty resolution: 0 to 255

void pwmBegin(int c) {             // c: 0 red, 1 green, 2 blue
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PINS[c], FREQ, BITS);  // core 3: one call per pin
#else
  ledcSetup(c, FREQ, BITS);         // core 2: set up channel c,
  ledcAttachPin(PINS[c], c);        // then connect it to the pin
#endif
}

void pwmWrite(int c, float level) {  // level from 0.0 to 1.0
  int duty = (int)(level * ((1 << BITS) - 1));  // 0 to 255
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(PINS[c], duty);          // core 3: by pin
#else
  ledcWrite(c, duty);                // core 2: by channel
#endif
}

void setup() {
  for (int c = 0; c < 3; c++) pwmBegin(c);
}

void loop() {
  for (int h = 0; h < 360; h += 5) {   // the hue, in degrees
    int i = h / 60;                    // which sixth of the wheel
    float f = h / 60.0 - i;            // how far into it, 0 to 1
    float r[6] = {1, 1 - f, 0, 0, f, 1};
    float g[6] = {f, 1, 1, 1 - f, 0, 0};
    float b[6] = {0, 0, f, 1, 1, 1 - f};
    pwmWrite(0, r[i]);
    pwmWrite(1, g[i]);
    pwmWrite(2, b[i]);
    delay(30);
  }
}
