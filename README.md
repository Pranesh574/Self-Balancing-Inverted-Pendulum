# ⚖️ Self-Balancing Inverted Pendulum (ESP32)

An ESP32-based self-balancing inverted pendulum controller built and simulated in **Wokwi**. This project uses an **MPU6050** IMU for real-time tilt estimation via a complementary filter, dual servo actuators for stabilization, and a **rotary encoder** for live on-the-fly PID gain tuning.

🔗 **[Run Live Simulation on Wokwi](https://wokwi.com/projects/483123195403541505)**

---

## ✨ Key Features

- **100 Hz Control Loop:** Deterministic `10 ms` (`10,000 µs`) loop timing for responsive stabilization.
- **Sensor Fusion (Complementary Filter):** Combines `98%` gyroscope rate integration with `2%` accelerometer pitch angle to prevent gyro drift while filtering out high-frequency vibration.
- **PID Stabilization:** Calculates corrective output around an upright `0°` setpoint with integral anti-windup clamping (`-30.0` to `30.0`).
- **Live Hardware PID Tuning:** Adjust `Kp`, `Ki`, and `Kd` in real time using a rotary encoder without recompiling or resetting the microcontroller.
- **Serial Telemetry:** Outputs live angle, control output, and active PID parameters at `115200` baud.

---

## 🛠️ Hardware & Pinout

| Component | Pin / Signal | ESP32 GPIO | Notes |
| :--- | :--- | :--- | :--- |
| **MPU6050 (IMU)** | `SDA` | `GPIO 21` | I2C Data |
| | `SCL` | `GPIO 22` | I2C Clock |
| **Left Servo** | `PWM` | `GPIO 18` | Driven at `90 + output` |
| **Right Servo** | `PWM` | `GPIO 19` | Driven at `90 - output` |
| **Rotary Encoder** | `CLK` | `GPIO 25` | Input Pullup |
| | `DT` | `GPIO 26` | Input Pullup |
| | `SW` | `GPIO 27` | Mode Switch (Debounced `250 ms`) |

---

## 🎛️ Live PID Tuning Guide

You can tune the controller while the simulation or hardware is running:

1. **Switch Active Parameter:** Press the **Rotary Encoder button (`SW`)** to cycle through the three modes:
   - `Mode 0`: **Kp** (Proportional) — steps by `±0.10` (Default: `2.40`)
   - `Mode 1`: **Ki** (Integral) — steps by `±0.02` (Default: `0.15`)
   - `Mode 2`: **Kd** (Derivative) — steps by `±0.01` (Default: `0.08`)
2. **Adjust Value:** Rotate the encoder knob clockwise to increase or counter-clockwise to decrease the selected gain.
3. **Monitor Output:** Open the Serial Monitor at **`115200` baud** to view live feedback:
   ```text
   Angle:1.42 Out:-3.5 | Kp:2.40 Ki:0.15 Kd:0.08 (Mode:0)
   ```

---

## 📦 Dependencies

To compile this project locally using the Arduino IDE or PlatformIO, install the following libraries:

- `Wire` (Built-in I2C library)
- `MPU6050` (by Electronic Cats / Jeff Rowberg)
- `ESP32Servo` (by Kevin Harrington)

---

## 🚀 Getting Started

1. Clone this repository:
   ```bash
   git clone https://github.com
   ```
2. Open `sketch.ino` in the **Arduino IDE** (select **ESP32 Dev Module**) or test it instantly in the **[Wokwi Simulator](https://wokwi.com)**.
3. Set Serial Monitor baud rate to **`115200`**.

---

## 👨‍💻 Author

**Pranesh.M**  
- Portfolio & AI Clone: [pranesh.ai.studio](https://ai.studio)  
- GitHub: [@Pranesh574](https://github.com)
