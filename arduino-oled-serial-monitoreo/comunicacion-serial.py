import serial
import psutil
import time

PUERTO = 'COM3'  # Cambia por tu puerto

arduino = serial.Serial(PUERTO, 9600, timeout=1)
time.sleep(2)

print("✅ Conectado — enviando CPU y RAM...")

while True:
    cpu = int(psutil.cpu_percent(interval=0.5))
    ram = int(psutil.virtual_memory().percent)

    arduino.write(f"{cpu},{ram}\n".encode())
    print(f"CPU: {cpu}%  |  RAM: {ram}%")
    time.sleep(0.5)