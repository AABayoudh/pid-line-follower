# Line-follower robots (2023–2025)

Arduino line followers built for Tunisian student robotics competitions, from a two-sensor bang-bang test in 2023 to an Arduino Mega robot with five IR sensors, PD control and wheel encoders in 2025. Every generation that survived is here, in order, so the progression is visible: on/off steering → analog QTR arrays with full PID → digital arrays with a lookup-table error and PD → encoder-assisted PD.

**Competitions:** ULT (2023) · INSAT (March 2024) · ESPRIT (2024) · 🥉 3rd place, RobotekIR 3.0, ISET Radès (2025 robot)

**Team:** Amen Allah Bayoudh (lead, firmware and wiring); the 2025 robot was built with Hamza Touati and Seif Ben Azzouz.

<p align="center">
  <img src="docs/images/wiring-mega-5ir-l298n.png" width="70%" alt="2025 robot wiring: Arduino Mega, five IR modules, L298N, two motors, 3.7 V LiPo">
</p>
<p align="center"><em>2025 robot wiring (Fritzing): Arduino Mega, five IR modules, start button, L298N driver, two gear motors.</em></p>

## Firmware generations

Each folder is a complete Arduino sketch; the first line of each file says what it does.

| Folder | Board · sensors | Control | Notes |
|---|---|---|---|
| `01_sensor_test_2023` | Arduino · 2 digital IR | — | Sensor check: prints go / left / right / stop on the serial monitor. |
| `02_pathfinder_bang_bang_2023` | Arduino · 4 digital IR | Bang-bang | First robot, "Pathfinder". After 20 s it switches to a second route with a 2 s stop at the crossing. |
| `03_ult_competition_2023` | Arduino · 4 digital IR | Bang-bang + state machine | ULT competition. Counts right-side markers to time its turns and the final stop. |
| `04_insat_qtr8_pid_2024` | Mega · QTR-8A analog | PID | INSAT competition, 30 March 2024. Line position 0–7000 from `QTRSensors`, Kp 0.2 / Ki 0.00001 / Kd 0.73, motors can reverse for tight turns. Waits for a start signal on pin 40. |
| `05_esprit_qtr6_wall_pitstop_2024` | Arduino · QTR-6A + HY-SRF05 ultrasonic | PID + 3-state mission | ESPRIT competition. Self-calibrates by sweeping left/right over the line, follows at base speed 80, crosses the line-less section straight, turns at the wall (5 cm), then follows at speed 150. Includes a pit-stop LED routine. |
| `06_five_ir_pd_2024` | Arduino · 5 digital IR | PD | Error from a 5-bit lookup table (−3…+3), Kp 36.6 / Kd 47. When all sensors lose the line, it spins toward the last known side. |
| `07_five_ir_pd_mega_2025` | Mega · 5 digital IR | PD | 2025 robot. Start button on pin 46, base PWM 120, same lookup table and lost-line recovery. |
| `08_encoder_assisted_pd_2025` | Mega · 5 digital IR + 2 wheel encoders | PD + encoder term | Encoders on interrupt pins 18/19. A third term `Ke × (ΔleftTicks − ΔrightTicks)` keeps both wheels at the same speed on straight sections. |

### How the controllers work

**Analog arrays (04, 05).** `qtr.readLineBlack()` returns a weighted line position (0 to 1000 × (sensors − 1)). The error is the distance from the centre, and the PID output is added to one motor and subtracted from the other:

```cpp
int error = 3500 - qtr.readLineBlack(sensorValues);   // 8 sensors -> centre 3500
P = error;  I += error;  D = error - lastError;  lastError = error;
int change = P*Kp + I*Ki + D*Kd;
forward_movement(200 + change, 200 - change);          // negative speed = reverse that wheel
```

**Digital arrays (06, 07, 08).** Five on/off sensors give 32 patterns. A lookup table maps each pattern to an error from −3 (line far left) to +3 (line far right); an all-white reading keeps the last error and triggers a spin toward it. The PD output then sets the two PWM values around a base speed.

```mermaid
flowchart LR
    IR[5 IR sensors] --> LUT[Pattern → error −3…+3]
    LUT --> PD[PD controller]
    ENC[Wheel encoders] -. version 08 .-> PD
    PD --> L298[L298N] --> M[2 gear motors]
    LUT -- line lost --> REC[Spin toward last error]
    REC --> L298
```

## Hardware files

| Path | Contents |
|---|---|
| `docs/images/wiring-mega-5ir-l298n.png` | Wiring of the 2025 robot (Fritzing). |
| `docs/images/tinkercad-circuit.png`, `tinkercad-concept.png` | Tinkercad concept (2025): Uno, L293D, HC-SR04 and two IR sensors, with a 3D model of the chassis. |
| `hardware/laser-cut/chassis-top.rld`, `chassis-front.rld` | Laser-cut chassis plates (RDWorks files, 2024–2025). |
| `hardware/simulation/esprit-2024.pdsprj` | Proteus 8 project used while writing the ESPRIT firmware. |

<p align="center">
  <img src="docs/images/tinkercad-concept.png" width="45%" alt="Tinkercad 3D concept">
  <img src="docs/images/tinkercad-circuit.png" width="50%" alt="Tinkercad circuit">
</p>

## Known issues (found while reviewing the code for this repository)

The sketches are kept exactly as they ran, apart from the description line at the top. Two things I would change today:

- In `07` and `08`, `GetError()` already stores the current error in `lastError`, so the derivative term `Kd × (error − lastError)` is zero most of the time and only acts when the robot re-centres. Version `06` does it right with a separate `prevError`.
- In `08`, the lost-line flag `F` is set but never cleared, so after losing the line once the robot keeps spinning. Version `07` resets it on every reading.

## Build

Arduino IDE. Versions 04 and 05 need the **QTRSensors** library (Pololu). Pin assignments are the `#define` lines at the top of each sketch.

## Author

Amen Allah Bayoudh, embedded systems and robotics engineering student (ISI Ariana, Tunisia).
