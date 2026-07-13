# ESP32 WiFi Sensing: CSI Action Recognition & Spatial Radar

![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Python](https://img.shields.io/badge/Python-3776AB?style=for-the-badge&logo=python&logoColor=white)
![PlatformIO](https://img.shields.io/badge/PlatformIO-F6822B?style=for-the-badge&logo=platformio&logoColor=white)
![Espressif](https://img.shields.io/badge/Espressif-E7352C?style=for-the-badge&logo=espressif&logoColor=white)

This repository contains a full-stack implementation of a **Device-Free WiFi Sensing System** using Channel State Information (CSI) extracted from ESP32 microcontrollers. 

By leveraging the physical properties of RF (Radio Frequency) waves—specifically constructive and destructive interference—this system acts as a spatial radar capable of detecting human presence, micro-movements, and gestures without requiring the subject to wear any sensors or devices.

## 📡 System Architecture (Connected Radar Topology)

Unlike standard sniffer-based CSI extraction, this project utilizes a highly reliable **Connected AP-STA Architecture** to force high-speed 802.11n (OFDM) packet transmission, ensuring rich and continuous CSI data extraction across 64 subcarriers.

1. **Transmitter (TX):** Operates in Access Point (AP) mode. It constantly blasts Unicast UDP packets targeted directly at the Receiver's IP address.
2. **Receiver (RX):** Operates in Station (STA) mode. It connects to the TX and extracts the CSI matrix from the incoming OFDM packets using ESP-IDF low-level callbacks.
3. **Analytics (PC/Host):** A Python backend reads the raw CSI data via Serial communication and renders a real-time heatmap visualization using Matplotlib.

## 📂 Project Structure

Based on the workspace tree, the repository is divided into three main components:

```text
ESP32_WIFI_SENSING/
├── csi_analytics/               # Python backend for data processing & visualization
│   ├── .env                     # Environment variables (if any)
│   ├── .gitignore
│   └── csi_heatmap.py           # Real-time heatmap rendering script
├── ESP32_CSI_Reciever/          # PlatformIO project for the Receiver node
│   ├── include/
│   ├── lib/
│   ├── src/
│   │   └── main.cpp             # RX firmware (STA mode, CSI extractor)
│   └── platformio.ini           # PIO configuration
├── ESP32_CSI_Transmitter/       # PlatformIO project for the Transmitter node
│   ├── include/
│   ├── lib/
│   ├── src/
│   │   └── main.cpp             # TX firmware (AP mode, OFDM injector)
│   └── platformio.ini           # PIO configuration
└── LICENSE
```
## 🛠️ Hardware Requirements
- **2x ESP32 Development Boards** (e.g., ESP32-S3, ESP32 DevKit V1)
- **2x Micro-USB / USB-C Cables** (Data sync capable)

- **(Power Source: 1x Power Bank or Wall Adapter** (for isolating the Transmitter)

## 🚀 Installation & Setup


### 1. Flashing the Microcontrollers (PlatformIO)

You will need [VS Code](https://code.visualstudio.com/) with the [PlatformIO](https://platformio.org/) extension installed.

#### A. Setup Transmitter (TX)

1. Open the `ESP32_CSI_Transmitter` folder in PlatformIO.
2. Build and Upload the firmware to the first ESP32.
3. Once successful, disconnect it from your PC and plug it into an external power source (Power Bank) in the corner of your room.

#### B. Setup Receiver (RX)

1. Open the `ESP32_CSI_Reciever` folder in PlatformIO.
2. Build and Upload the firmware to the second ESP32.
3. Leave this ESP32 connected to your PC.
4. Note: Ensure the TX is powered ON before the RX, as the RX needs to connect to the TX's Access Point during boot.

### 2. Python Analytics Setup

Navigate to the analytics directory and set up your Python environment.

```bash
cd csi_analytics
python3 -m venv venv
source venv/bin/activate  # On Windows use `venv\Scripts\activate`
```

Install the required dependencies:

```bash
pip install numpy matplotlib pyserial
```

*Note: You may need to edit the `SERIAL_PORT` variable inside `csi_heatmap.py` to match your operating system's active USB port (e.g., `COM3` for Windows, `/dev/cu.usbmodem...` for macOS).*

## 🏃‍♂️ Usage
1. Ensure the **Transmitter** is powered on and placed 2-3 meters away from the Receiver.
2. Ensure the **Receiver** is connected to your PC.
3. Run the visualization script:
```bash
python csi_heatmap.py
```
4. A Matplotlib window will appear. Walk between the Line-of-Sight (LoS) of the two ESP32s to observe real-time spatial perturbations represented by shifting color matrices.
   - **Red/Warm Colors:** Constructive interference (Signal amplification).
   - **Blue/Cool Colors:** Destructive interference (Signal cancellation).
   - **Green:** Baseline/Neutral environment.

## 🗺️ Roadmap & Future Work

- [x] Establish stable CSI extraction pipeline (AP-STA Unicast).
- [x] Real-time 2D Heatmap visualization.
- [ ] Export raw data to CSV for Machine Learning datasets.
- [ ] Train a Deep Learning model (e.g., 1D-CNN or LSTM) for Human Action Recognition (Walking vs. Sitting vs. Falling).
- [ ] Expand to multi-receiver topology for 2D/3D Device-Free Spatial Localization (AoA & ToF tracking).

## 📄 License
This project is licensed under the terms specified in the `LICENSE` file.
