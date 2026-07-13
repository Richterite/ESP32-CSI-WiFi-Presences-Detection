import serial
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
from collections import deque
import sys
import os
import dotenv

dotenv.load_dotenv()


SERIAL_PORT = os.getenv("SERIAL_PORT")
BAUD_RATE = 115200
MAX_FRAMES = 100
SUBCARRIERS = 64

data_buffer = deque([np.zeros(SUBCARRIERS)] * MAX_FRAMES, maxlen=MAX_FRAMES)


print(f" Connecting to {SERIAL_PORT}...")
try:
    ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=0.1)
    print("Koneksi berhasil! Menunggu gelombang data masuk...")
    print("(Tutup jendela grafik Matplotlib atau tekan Ctrl+C untuk berhenti)")
except serial.SerialException as e:
    print(f"\n[ERROR] Gagal membuka port serial: {e}")
    sys.exit()


fig, ax = plt.subplots(figsize=(10, 6))
cax = ax.imshow(np.array(data_buffer).T, aspect='auto', cmap='jet', vmin=-30, vmax=30)

ax.set_title('Real-time CSI Heatmap (64 Subcarriers)')
ax.set_xlabel('Time (Frames)')
ax.set_ylabel('Subcarriers Index (0-63)')
fig.colorbar(cax, label='Raw ADC Amplitude')


def update(frame):
    has_new_data = False
    

    while ser.in_waiting > 0:
        try:
            line = ser.readline().decode('utf-8', errors='ignore').strip()
            
            if line.startswith("CSI,"):
                parts = line.split(",")
                if len(parts) >= 66:
                    print(f"Received CSI frame: {line}")
                    csi_values = np.array(parts[2:66], dtype=int)
                    data_buffer.append(csi_values)
                    has_new_data = True
        except Exception:
    
            pass
            
    
    if has_new_data:
        cax.set_array(np.array(data_buffer).T)
        
    return [cax]

ani = FuncAnimation(fig, update, blit=True, interval=30, cache_frame_data=False)

try:
    plt.show() 
except KeyboardInterrupt:
    print("\n[INFO] Dihentikan oleh pengguna.")
finally:
    ser.close()
    print("[INFO] Port serial telah ditutup dengan aman.")