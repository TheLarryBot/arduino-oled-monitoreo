# 🖥️ PC Monitor OLED — Arduino + SSD1306

> Muestra el uso de CPU y RAM en tiempo real en una pantalla OLED SSD1306 bicolor (amarillo/azul) conectada a un Arduino.

![Arduino](https://img.shields.io/badge/Arduino-Uno%20%2F%20Nano-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![Python](https://img.shields.io/badge/Python-3.x-3776AB?style=for-the-badge&logo=python&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)

---

## 📸 Vista de la pantalla

```
┌─────────────────────────────┐
│     * PC MONITOR *          │  ← Zona amarilla (16px)
│─────────────────────────────│
│ CPU             87%         │
│ [███████████████░░░░░░░░░]  │
│                             │
│ RAM             63%         │
│ [████████████░░░░░░░░░░░░]  │
│    !! CPU CRITICA !!        │  ← Aparece si CPU > 90%
└─────────────────────────────┘
```

La pantalla bicolor se aprovecha así:
- 🟡 **Franja amarilla (0–15px):** Título permanente `* PC MONITOR *`
- 🔵 **Zona azul (16–63px):** Porcentajes, barras de progreso y alertas

---

## 🛒 Materiales

| Componente | Cantidad |
|---|---|
| Arduino Uno o Nano | 1 |
| Pantalla OLED SSD1306 128x64 bicolor | 1 |
| Cables jumper | 4 |

---

## 🔌 Conexión

```
OLED VCC  →  Arduino 5V
OLED GND  →  Arduino GND
OLED SDA  →  Arduino A4
OLED SCL  →  Arduino A5
```

---

## 📦 Instalación

### Librerías de Arduino
En el IDE ve a **Sketch → Include Library → Manage Libraries** e instala:
- `Adafruit SSD1306`
- `Adafruit GFX Library`

### Dependencias de Python
```bash
pip install pyserial psutil
```

---

## 🚀 Uso

**1.** Sube `oled.ino` al Arduino desde el IDE.

**2.** Cierra el monitor serial del IDE (libera el puerto).

**3.** Edita el puerto en `comunicacion-serial.py`:
```python
PUERTO = 'COM3'              # Windows
# PUERTO = '/dev/ttyUSB0'   # Linux / Mac
```

**4.** Ejecuta el script:
```bash
python comunicacion-serial.py
```

---

## 📁 Estructura del proyecto

```
arduino-oled-serial-monitoreo/
├── arduino/
│   └── oled.ino    # Código del Arduino
├── python/
│   └── comunicacion-serial.py        # Script que lee CPU y RAM
└── README.md
```

---

## ⚡ Comportamiento

| CPU | Pantalla |
|-----|----------|
| 0% – 50% | Barra corta, sin alerta |
| 50% – 90% | Barra media, sin alerta |
| +90% | Barra llena + caja **!! CPU CRITICA !!** parpadeante |

---

## 🔧 Personalización

Cambiar el título:
```cpp
display.print("* PC MONITOR *"); // Edita este texto
```

Ajustar el umbral de alerta:
```cpp
if (cpu > 90) { // Cambia 90 por el valor que prefieras
```

---

## 📄 Licencia

MIT — libre de usar, modificar y compartir.
