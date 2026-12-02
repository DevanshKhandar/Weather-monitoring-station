# Multi-Sensor Weather Monitoring Station

Embedded C/C++ firmware and custom **3D-printed mechanical sensor housings** for a real-time environmental monitoring station integrating wind direction, industrial `4–20 mA` wind speed, 18-bit UV/ambient light, rainfall intensity, and ESP32-CAM SD logging.

---

## Overview

Built during hardware prototyping for multi-sensor environmental data acquisition, this repository contains the sensor-level firmware, signal-conditioning routines, and 3D-printable mechanical assemblies (`.stl`) for measuring outdoor meteorological parameters reliably:

* **8-Direction Rotary Wind Vane (`Wind_direction_detector.ino`):** Reads an 8-element radial sensor ring (`North, NE, East, SE, South, SW, West, NW` on digital pins `2–9`) with hardware pull-ups and `5 ms` state-confirmation debouncing to reject contact/magnetic bounce during direction transitions.
* **Industrial `4–20 mA` Anemometer Signal Conditioning (`Anemometer.ino`):** Converts a `4–20 mA` current-loop wind-speed transmitter across a `250 Ω` precision burden resistor (`1.0–5.0 V` -> `0–30 m/s`), applying calibration scaling alongside parallel **10-sample Moving Average (MA)** and **Exponential Moving Average (`EMA, α = 0.2`)** filters.
* **18-Bit UV & Ambient Light Sensing (`LTR390.ino`, `Light_Sensor.ino`):** Interfaces an **Adafruit LTR390** optical sensor over ESP32 hardware I2C (`SDA = 21, SCL = 22`) at `3x` gain and `18-bit` ADC resolution, alternating between ultraviolet (`UVS`) and visible ambient-light (`ALS`) measurement modes.
* **Precipitation & Field Logging (`Rain_Intensity.ino`, `ESP_cam_SD.ino`):** Analog rainfall intensity monitoring paired with ESP32-CAM microSD snapshot and event logging.
* **Custom 3D-Printed Mechanical Hardware (`*.stl`):** Custom CAD models for the station base (`Base.stl`), anemometer rotor cups (`Cucchiaio.stl`), and rain-gauge collection funnel (`Imbuto.stl`).

---

## Repository Contents

| File | Description |
| :--- | :--- |
| `Wind_direction_detector.ino` | 8-channel cardinal/intercardinal wind-vane decoder with `5 ms` debounce noise rejection |
| `Anemometer.ino` | `4–20 mA` (`250 Ω` burden) wind-speed acquisition with calibration factor, Moving Average, and EMA filtering |
| `LTR390.ino` | ESP32 I2C driver for 18-bit UV (`UVS`) and Ambient Light (`ALS`) acquisition via LTR390 |
| `Rain_Intensity.ino` / `Light_Sensor.ino` | Rainfall intensity and auxiliary ambient light bring-up sketches |
| `ESP_cam_SD.ino` | ESP32-CAM onboard microSD capture and logging firmware |
| `Base.stl` / `Cucchiaio.stl` / `Imbuto.stl` | 3D-printable mechanical parts (mounting base, anemometer cup, rain funnel) |

---

## Hardware Stack

* **Controllers:** ESP32 / ESP32-CAM, Arduino-compatible MCU
* **Sensors:** 8-channel Hall/optical wind-vane ring, `4–20 mA` cup anemometer (`250 Ω` shunt), LTR390 I2C UV/ALS sensor, rain-intensity sensor
* **CAD & Fabrication:** Fusion 360 / FDM 3D Printing (`STL` + sliced toolpaths)

---

## Author

**Devansh Khandar**  
B.Tech in Electronics & Telecommunication (Honors in AI/ML), DJ Sanghvi College of Engineering  
[Portfolio](https://devanshkhandar-portfolio.vercel.app/) | [LinkedIn](https://www.linkedin.com/in/devansh-khandar-9573a521a/)
