# Line-Follower Bot

A five-sensor line-following robot: Arduino firmware for the physical robot, and a Python simulator for trying out line-following control.

```
arduino/line_follower/   firmware for the robot
simulator/               Pygame simulator (third-party, see Credits)
```

## Firmware

[`line_follower.ino`](arduino/line_follower/line_follower.ino) reads five digital line sensors and drives two DC motors by PWM through an H-bridge. It is a rule-based controller, checked in this order on every loop:

| Sensors on the line | Action |
|---|---|
| Both outer sensors | Stop (end of track) |
| One outer sensor | Sharp turn: one wheel stopped, the other at PWM 220 |
| One inner sensor | Gentle turn: wheels at PWM 80 and 200 |
| Centre only, or none | Straight ahead at PWM 160 |

| Function | Pins |
|---|---|
| Left motor (IN1, IN2, EN1) | 8, 9, 10 |
| Right motor (IN3, IN4, EN2) | 12, 13, 11 |
| Sensors, far left to far right | A5, A4, A3, A1, A0 |

Open the folder in the Arduino IDE, choose your board and upload.

## Simulator

The simulator models a differential-drive robot with line sensors and a PID controller.

```bash
cd simulator
pip install -r requirements.txt
cd scripts
python setup.py   # place the robot and its sensors
python main.py    # run the simulation
```

Robot parameters are at the top of `simulator/scripts/setup.py`. The control logic is in `simulator/scripts/main.py`.

## Credits

The simulator is by Yan Victor: [yanvgf/line-follower-simulator](https://github.com/yanvgf/line-follower-simulator). Its Python code is used here unchanged, with a different track image.
