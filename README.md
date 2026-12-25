# Vehicle Bot and IoT Vehicle Monitoring

A collection of Arduino/ESP8266 sketches exploring two-wheel DC motor control and connected vehicle monitoring. The repository currently contains separate experiments rather than one integrated vehicle-control application.

## Repository Contents

| File | Purpose |
|---|---|
| `ve.ino` | Basic two-motor driver test. Sets PWM speed, drives both motors forward, stops, reverses, and stops again. |
| `Hackathon.ino` | ESP8266-based vehicle monitoring prototype. Reads distance, temperature, gas, vibration, and a digital speed input; triggers local alerts and uploads readings to ThingSpeak. |
| `ESP2866.ino` | Incomplete ESP8266 sketch containing Wi-Fi header declarations only. It does not currently implement a working feature. |

## Project Details

### 1. DC motor direction and speed test

The `ve.ino` sketch controls two DC motor channels through a dual H-bridge motor driver.

- Uses two enable pins for PWM speed control.
- Uses four direction pins to control the two motor channels.
- Runs a timed forward → stop → reverse → stop sequence.
- The PWM value is currently set to 100 (on the usual 0–255 Arduino PWM scale).

**Typical hardware:** Arduino-compatible board, dual H-bridge motor driver, two DC motors, suitable motor power supply, and jumper wires.

### 2. IoT vehicle monitoring prototype

The `Hackathon.ino` sketch combines several sensor inputs with Wi-Fi connectivity.

- Ultrasonic sensor: estimates obstacle distance.
- DHT11: reads temperature.
- MQ-135: reads an analogue gas-sensor value.
- SW-420: reads a vibration/digital event.
- IR input: provides a basic digital speed signal.
- Buzzer and red LED: provide local warnings.
- ThingSpeak: receives distance, temperature, gas, speed, and vibration fields.

A distance below the configured threshold (20 cm) activates the warning output. A vibration event also triggers an alert. The sketch attempts to publish the readings periodically.

> The speed calculation in the current sketch is a placeholder based on a digital read; it is not a calibrated speed measurement. Sensor thresholds and pin assignments must be checked against the actual board and wiring.

## Getting Started

1. Open the required `.ino` file in the Arduino IDE.
2. Install the ESP8266 board package for the Wi-Fi monitoring sketch.
3. Install the libraries used by that sketch: **ThingSpeak** and **DHT sensor library** (and their required dependencies).
4. Connect the sensors, motor driver, and outputs according to the pin definitions in the selected sketch.
5. Configure Wi-Fi and ThingSpeak credentials locally before uploading.
6. Select the correct board and port, compile, and upload.

For the motor test, use the board and motor-driver pin mapping defined in `ve.ino`; do not assume it is the same wiring as the ESP8266 monitoring sketch.

## Safety and Configuration Notes

- **Credentials:** The source history has contained Wi-Fi and ThingSpeak credentials. Rotate any credentials that were ever committed publicly, remove secrets from tracked source files, and use local configuration or environment-specific secret handling before publishing further changes.
- Do not power motors directly from a microcontroller GPIO pin. Use a suitable motor driver and a separate appropriately rated motor supply, with a common ground where required.
- Verify ESP8266 pin capabilities and board-specific pin numbering before wiring. Some numeric pin assignments in the sketch may not map directly to the labels on a development board.
- Test sensor readings and alert thresholds before relying on them in a moving vehicle.
- These sketches are prototypes and are not a certified vehicle safety system.

## Current Scope

The repository is best understood as a set of vehicle-related embedded experiments: basic motor actuation and an IoT sensor-monitoring prototype. The sketches are separate and should be integrated and validated before being treated as a single autonomous vehicle system.

## License

No license is currently specified.