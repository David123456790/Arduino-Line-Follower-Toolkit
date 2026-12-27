# Arduino Line Follower Toolkit

An open-source starter project for building a two-wheel Arduino line-following robot with three digital infrared sensors. Intended for robotics learners and school projects.

## What's included

| Example | Purpose |
|---|---|
| [BasicFollower](examples/BasicFollower/BasicFollower.ino) | Simple sensor-based steering |
| [PIDFollower](examples/PIDFollower/PIDFollower.ino) | Time-aware PID steering with configurable gains |

Both examples use only the standard Arduino core, support configurable sensor polarity and motor direction, and implement time-limited line-loss recovery.

## Getting started

1. Use an Arduino Uno, a TB6612FNG motor driver, three digital infrared sensors and two DC geared motors.
2. Follow the [wiring guide](docs/WIRING.md).
3. Open one example in the Arduino IDE. Select Arduino Uno and upload.
4. Raise the wheels for the first test; follow the [tuning guide](docs/TUNING.md) before driving.

The default pin map and gains are suggestions; adapt them to your own hardware. This is an initial release. Actual robot performance has not been verified on physical hardware.

## Հայերեն

Այս նախագիծը նախատեսված է Arduino-ով գծին հետևող ռոբոտ պատրաստելու և ծրագրավորում սովորելու համար։ Այն ներառում է սովորական և PID կառավարման ծրագրեր, միացման աղյուսակ, փորձարկման քայլեր և կարգավորման ուղեցույց։

## Contributing

Bug reports, hardware test results, documentation improvements, and pull requests are welcome. Include your hardware and the steps needed to reproduce a problem. Do not include private information or credentials.

## License

[MIT](LICENSE).
