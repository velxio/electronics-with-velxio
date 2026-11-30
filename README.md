# Material for *Electronics with Velxio*

The Velxio projects, programs and simulation data for every practice of the book *Electronics with Velxio: From Ohm's Law to the ESP32, Simulating Every Circuit*, by David Montero Crespo. Each project opens in [Velxio](https://velxio.dev), an electronics simulator that runs in the browser with nothing to install.

## How to open a practice

1. Download the practice's `.vlx` file. On GitHub, open the file and click the download button, or download the whole repository with **Code → Download ZIP**.
2. Open <https://velxio.dev/editor> and click **Import project**.
3. Choose the `.vlx` file. A circuit without a board is simulated as soon as it appears, and the instruments read at once. A circuit with a board runs when you click **Run**.

Chapter 1 of the book shows the whole process step by step.

## Layout

The `projects/` folder has one folder per chapter and, inside it, one per practice, numbered as in the book. The book names each project by this path, for example `projects/ch03/03-01-ohms-law-line/ohms-law.vlx`:

```
projects/
  ch03/
    03-01-ohms-law-line/
      ohms-law.vlx          the Velxio project
      data/sweep.csv        the readings behind the book's table and plot
    03-02-led-curve/
    03-03-led-resistor/
    extras/                 projects behind figures and examples that are not practices
```

Practices with a board also have the program as `sketch.ino` (and its other files), the same code that is inside the `.vlx` file.

The `data/` files hold the values simulated with Velxio's own engine as it was in November 2026, the numbers printed in the book. Compare them with your readings, or make your own plots from them. Later versions of Velxio may differ in the last digit.

## Practices

| Chapter | Practice | Folder |
|---|---|---|
| 1. Velxio, Your Electronics Lab | 1.1 Light an LED from a battery | [`projects/ch01/01-01-first-led`](projects/ch01/01-01-first-led) |
|  | 1.2 Measure with the voltmeter and the ammeter | [`projects/ch01/01-02-measure`](projects/ch01/01-02-measure) |
| 2. Charge, Current, and Voltage | 2.1 Open and close a circuit | [`projects/ch02/02-01-open-close`](projects/ch02/02-01-open-close) |
|  | 2.2 Batteries in parallel | [`projects/ch02/02-02-cells`](projects/ch02/02-02-cells) |
| 3. Resistance, Ohm's Law, and Power | 3.1 The straight line of Ohm's law | [`projects/ch03/03-01-ohms-law-line`](projects/ch03/03-01-ohms-law-line) |
|  | 3.2 The curve of an LED | [`projects/ch03/03-02-led-curve`](projects/ch03/03-02-led-curve) |
|  | 3.3 Choosing an LED resistor | [`projects/ch03/03-03-led-resistor`](projects/ch03/03-03-led-resistor) |
| 4. Series Circuits and Kirchhoff's Voltage Law | 4.1 Three resistors in series | [`projects/ch04/04-01-three-resistors`](projects/ch04/04-01-three-resistors) |
|  | 4.2 Checking Kirchhoff's voltage law | [`projects/ch04/04-02-kvl-loop`](projects/ch04/04-02-kvl-loop) |
|  | 4.3 Cells in series (all the same way) | [`projects/ch04/04-03-cells-in-series`](projects/ch04/04-03-cells-in-series) |
|  | 4.4 Two LEDs in series (find the fault) | [`projects/ch04/04-04-two-leds`](projects/ch04/04-04-two-leds) |
| 5. Parallel Circuits and Kirchhoff's Current Law | 5.1 Resistors in parallel | [`projects/ch05/05-01-resistors-in-parallel`](projects/ch05/05-01-resistors-in-parallel) |
|  | 5.2 A series-parallel circuit step by step | [`projects/ch05/05-02-series-parallel`](projects/ch05/05-02-series-parallel) |
|  | 5.3 LEDs in parallel: one resistor each | [`projects/ch05/05-03-leds-in-parallel`](projects/ch05/05-03-leds-in-parallel) |
| 6. Voltage Dividers and Real Sources | 6.1 A divider that halves | [`projects/ch06/06-01-divider-halves`](projects/ch06/06-01-divider-halves) |
|  | 6.2 The divider sags under load | [`projects/ch06/06-02-divider-under-load`](projects/ch06/06-02-divider-under-load) |
|  | 6.3 An LDR divider with a 390 kΩ resistor | [`projects/ch06/06-03-ldr-light`](projects/ch06/06-03-ldr-light) |
| 7. Capacitors and RC Circuits | 7.1 The charging curve of a capacitor | [`projects/ch07/07-01-charging-curve`](projects/ch07/07-01-charging-curve) |
|  | 7.2 Change R and C and measure the time constant | [`projects/ch07/07-02-time-constant`](projects/ch07/07-02-time-constant) |
|  | 7.3 An RC timer that turns an LED off | [`projects/ch07/07-03-led-timer`](projects/ch07/07-03-led-timer) |
| 8. Inductors, RL Circuits, and Relays | 8.1 The current in an inductor | [`projects/ch08/08-01-rl-current`](projects/ch08/08-01-rl-current) |
|  | 8.2 The kick of a coil that is switched off (with a flyback diode) | [`projects/ch08/08-02-inductive-kick`](projects/ch08/08-02-inductive-kick) |
|  | 8.3 Relay pick-up and drop-out | [`projects/ch08/08-03-relay-pushbutton`](projects/ch08/08-03-relay-pushbutton) |
| 9. AC Signals and How to See Them | 9.1 A second sine wave, shifted in time | [`projects/ch09/09-01-sine-wave`](projects/ch09/09-01-sine-wave) |
|  | 9.2 A square wave and its average value | [`projects/ch09/09-02-square-wave`](projects/ch09/09-02-square-wave) |
| 10. Filters and Frequency Response | 10.1 A low-pass filter at 1 kHz | [`projects/ch10/10-01-low-pass`](projects/ch10/10-01-low-pass) |
|  | 10.2 A high-pass filter | [`projects/ch10/10-02-high-pass`](projects/ch10/10-02-high-pass) |
|  | 10.3 Finding the resonance of an RLC | [`projects/ch10/10-03-rlc-resonance`](projects/ch10/10-03-rlc-resonance) |
| 11. Diodes: Rectify, Clip, and Protect | 11.1 Half-wave rectifier with a filter capacitor | [`projects/ch11/11-01-half-wave`](projects/ch11/11-01-half-wave) |
|  | 11.2 Bridge rectifier and filter capacitor | [`projects/ch11/11-02-bridge`](projects/ch11/11-02-bridge) |
|  | 11.3 Biased clipper (D1 to a 2 V supply) | [`projects/ch11/11-03-clipper`](projects/ch11/11-03-clipper) |
| 12. Power Supplies: Zener Diodes and Regulators | 12.1 The curve of a Zener diode | [`projects/ch12/12-01-zener-regulator`](projects/ch12/12-01-zener-regulator) |
|  | 12.2 A 7805 on the bench supply | [`projects/ch12/12-02-7805-supply`](projects/ch12/12-02-7805-supply) |
|  | 12.3 An adjustable supply with an LM317 | [`projects/ch12/12-03-lm317-supply`](projects/ch12/12-03-lm317-supply) |
| 13. The Transistor as a Switch | 13.1 An LED switched by an NPN transistor | [`projects/ch13/13-01-npn-led-switch`](projects/ch13/13-01-npn-led-switch) |
|  | 13.2 A MOSFET switch | [`projects/ch13/13-02-mosfet-switch`](projects/ch13/13-02-mosfet-switch) |
|  | 13.3 The night light with the module as it comes | [`projects/ch13/13-03-night-light`](projects/ch13/13-03-night-light) |
| 14. Transistor Amplifiers | 14.1 Common-emitter amplifier | [`projects/ch14/14-01-common-emitter`](projects/ch14/14-01-common-emitter) |
|  | 14.2 Emitter follower | [`projects/ch14/14-02-emitter-follower`](projects/ch14/14-02-emitter-follower) |
| 15. The Operational Amplifier | 15.1 Inverting amplifier (ideal op amp) | [`projects/ch15/15-01-inverting`](projects/ch15/15-01-inverting) |
|  | 15.2 Non-inverting amplifier | [`projects/ch15/15-02-non-inverting`](projects/ch15/15-02-non-inverting) |
|  | 15.3 Summing two signals | [`projects/ch15/15-03-summing`](projects/ch15/15-03-summing) |
| 16. Comparators and Sensor Conditioning | 16.1 Comparator with an LED | [`projects/ch16/16-01-comparator-led`](projects/ch16/16-01-comparator-led) |
|  | 16.2 The NTC module on its own | [`projects/ch16/16-02-thermostat`](projects/ch16/16-02-thermostat) |
|  | 16.3 The same circuit with a PC817 | [`projects/ch16/16-03-optocoupler`](projects/ch16/16-03-optocoupler) |
| 17. Binary Numbers and Logic Levels | 17.2 Counting in binary with LEDs | [`projects/ch17/17-01-binary-counter`](projects/ch17/17-01-binary-counter) |
|  | 17.1 A logic probe | [`projects/ch17/17-02-logic-probe`](projects/ch17/17-02-logic-probe) |
|  | 17.3a A divider from 5 V to 3.3 V logic | [`projects/ch17/17-03-level-shifting`](projects/ch17/17-03-level-shifting) |
| 18. Logic Gates and Boolean Algebra | 18.1 An alarm with an AND gate | [`projects/ch18/18-01-and-alarm`](projects/ch18/18-01-and-alarm) |
|  | 18.2 An OR gate with two pushbuttons | [`projects/ch18/18-02-or-pushbuttons`](projects/ch18/18-02-or-pushbuttons) |
|  | 18.3 Everything with NAND: a half adder | [`projects/ch18/18-03-nand-half-adder`](projects/ch18/18-03-nand-half-adder) |
| 19. Combinational Circuits | 19.1 Half adder | [`projects/ch19/19-01-half-adder`](projects/ch19/19-01-half-adder) |
|  | 19.2 Full adder | [`projects/ch19/19-02-full-adder`](projects/ch19/19-02-full-adder) |
|  | 19.3 A BCD-to-7-segment decoder | [`projects/ch19/19-03-bcd-decoder`](projects/ch19/19-03-bcd-decoder) |
| 20. Flip-Flops, Counters, and Debouncing | 20.1 An SR latch from NAND gates | [`projects/ch20/20-01-sr-latch`](projects/ch20/20-01-sr-latch) |
|  | 20.2 A 4-bit ripple counter | [`projects/ch20/20-02-ripple-counter`](projects/ch20/20-02-ripple-counter) |
|  | 20.3 Debouncing with an RC and a 74HC14 | [`projects/ch20/20-03-debounce`](projects/ch20/20-03-debounce) |
| 21. Between Analog and Digital: ADC and DAC | 21.1 A 4-bit R-2R DAC | [`projects/ch21/21-01-r2r-dac`](projects/ch21/21-01-r2r-dac) |
|  | 21.2 Filtered PWM as a DAC | [`projects/ch21/21-02-pwm-dac`](projects/ch21/21-02-pwm-dac) |
|  | 21.3 A 2-bit flash ADC | [`projects/ch21/21-03-flash-adc`](projects/ch21/21-03-flash-adc) |
| 22. Your First Microcontroller | 22.1 The blinking LED | [`projects/ch22/22-01-blink`](projects/ch22/22-01-blink) |
|  | 22.2 Messages on the serial monitor | [`projects/ch22/22-02-serial-monitor`](projects/ch22/22-02-serial-monitor) |
| 23. Digital Inputs and Outputs | 23.1 A pushbutton turns on an LED | [`projects/ch23/23-01-button-led`](projects/ch23/23-01-button-led) |
|  | 23.2 How much current a pin can deliver | [`projects/ch23/23-02-pin-current`](projects/ch23/23-02-pin-current) |
|  | 23.3 A light sequence | [`projects/ch23/23-03-light-sequence`](projects/ch23/23-03-light-sequence) |
| 24. Analog Inputs and PWM | 24.1 Reading a potentiometer | [`projects/ch24/24-01-pot-reader`](projects/ch24/24-01-pot-reader) |
|  | 24.2 An LED that fades in | [`projects/ch24/24-02-fade-led`](projects/ch24/24-02-fade-led) |
|  | 24.3 Measuring a capacitor's charge with the ADC | [`projects/ch24/24-03-capacitor-charge`](projects/ch24/24-03-capacitor-charge) |
| 25. Time, Interrupts, and State Machines | 25.1 A traffic light as a state machine | [`projects/ch25/25-01-traffic-light`](projects/ch25/25-01-traffic-light) |
|  | 25.2 A rotary encoder with interrupts | [`projects/ch25/25-02-rotary-encoder`](projects/ch25/25-02-rotary-encoder) |
| 26. Serial, I²C, and SPI | 26.1 Scanning the I2C bus | [`projects/ch26/26-01-i2c-scanner`](projects/ch26/26-01-i2c-scanner) |
|  | 26.2 Text on an LCD | [`projects/ch26/26-02-lcd-hello`](projects/ch26/26-02-lcd-hello) |
|  | 26.3 Reading a BMP280 | [`projects/ch26/26-03-bmp280`](projects/ch26/26-03-bmp280) |
| 27. Motors and Actuators | 27.1 Fan speed with PWM | [`projects/ch27/27-01-fan-pwm`](projects/ch27/27-01-fan-pwm) |
|  | 27.2 Direction and speed with an L293D | [`projects/ch27/27-02-l293d-direction`](projects/ch27/27-02-l293d-direction) |
|  | 27.3 Moving a servo | [`projects/ch27/27-03-servo`](projects/ch27/27-03-servo) |
| 28. From the Arduino to the ESP32 | 28.1 Blink on the ESP32 | [`projects/ch28/28-01-esp32-blink`](projects/ch28/28-01-esp32-blink) |
|  | 28.2 An RGB LED with LEDC | [`projects/ch28/28-02-rgb-ledc`](projects/ch28/28-02-rgb-ledc) |
|  | 28.3 Two ADC channels | [`projects/ch28/28-03-dual-adc`](projects/ch28/28-03-dual-adc) |
| 29. Wi-Fi and HTTP | 29.1 Scanning for Wi-Fi networks | [`projects/ch29/29-01-wifi-scan`](projects/ch29/29-01-wifi-scan) |
|  | 29.2 Connecting to a network | [`projects/ch29/29-02-wifi-connect`](projects/ch29/29-02-wifi-connect) |
|  | 29.3 A web server that switches an LED | [`projects/ch29/29-03-http-server`](projects/ch29/29-03-http-server) |
| 30. MQTT and the Internet of Things | 30.1 Publishing data over MQTT | [`projects/ch30/30-01-mqtt-publish`](projects/ch30/30-01-mqtt-publish) |
|  | 30.2 Controlling an LED from MQTT | [`projects/ch30/30-02-mqtt-led`](projects/ch30/30-02-mqtt-led) |
| 31. Final Project: A Connected Weather Station | 31.1 The complete station | [`projects/ch31/31-01-station`](projects/ch31/31-01-station) |

## Errors and questions

If a project does not open, or a reading differs from the book by more than the last digit, open an issue at <https://github.com/velxio/electronics-with-velxio/issues>. Say which practice, what you did, and what you saw.

## License

- The Velxio projects (`.vlx`) and the simulation data (`data/`) are licensed under the [Creative Commons Attribution 4.0 International License](LICENSE-CC-BY-4.0.md) (CC BY 4.0).
- The programs (`.ino`, `.h`, `.cpp` files, and the code inside the projects) are licensed under the [MIT License](LICENSE-MIT.md).

Give credit as: *David Montero Crespo, material for* Electronics with Velxio *(2026), https://github.com/velxio/electronics-with-velxio*.

The book itself is licensed separately, under CC BY-NC-SA 4.0.
