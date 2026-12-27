# Wiring and first run

## Hardware

- Arduino Uno (ATmega328P, 5 V logic)
- TB6612FNG dual motor driver breakout
- Two DC geared motors and wheels
- Three digital reflective IR sensor modules (with digital output)
- Battery/power supply suitable for the motor voltage and stall current

## Pin map

| Device | Arduino Uno pin |
|---|---|
| Left sensor DO | D2 |
| Center sensor DO | D3 |
| Right sensor DO | D4 |
| TB6612 PWMA | D5 |
| TB6612 PWMB | D6 |
| TB6612 AIN1 | D7 |
| TB6612 AIN2 | D8 |
| TB6612 BIN1 | D9 |
| TB6612 BIN2 | D10 |
| TB6612 STBY | D11 |
| TB6612 VCC (logic) | 5V |
| Sensor VCC | 5V, only if rated for it |
| All grounds | GND (common) |

```text
Top view, forward ↑

      [L] [C] [R]    ← infrared sensors
      D2  D3  D4
       ┌────────┐
       │  UNO   │
       └────────┘
 D5–D11     │ GND
       ┌───────────┐
       │ TB6612FNG │ ← VM from motor battery
       └───────────┘
      AO1/AO2   BO1/BO2
        left      right
        motor     motor
```

Connect VM to a separate suitable motor supply; do not power the motors from the Uno's 5 V or USB output. Connect AO1/AO2 to the left motor and BO1/BO2 to the right motor. Use a common ground between the logic supply, motor supply, Arduino and sensors. Follow the actual breakout labels and voltage/current limits. Disconnect power while wiring; avoid short circuits. Use a low-voltage supply and an accessible switch.

## Initial setup

1. Mount sensors at equal spacing, near the front and at the manufacturer's recommended height.
2. Adjust the sensor thresholds so each digital output changes reliably over the line.
3. Set LINE_LEVEL to LOW or HIGH according to the measured output on the line.
4. Open either example in Arduino IDE; choose Arduino Uno and the correct port.
5. Raise the wheels before uploading. Upload with a way to disconnect motor power immediately.
6. Put the center sensor over the line, and check that both wheels rotate forward. If needed, change LEFT_REVERSED or RIGHT_REVERSED.
7. Test slowly on a straight track, then curves, then tune the controller.

Both sketches wait for a detectable line before driving. If the line is lost, they search in the last known turning direction for at most 350 ms before setting both motor outputs to zero. That is not an emergency-stop system. Wide lines and intersections can activate both outer sensors, which are treated as centered; there is no route-planning or intersection logic.
