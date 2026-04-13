#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int leds[10] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
int cpu = 0;
int ram = 0;

// Animación de alerta
bool parpadeo = false;

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < 10; i++) {
    pinMode(leds[i], OUTPUT);
  }

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();

  // ── Pantalla de bienvenida ──
  // Zona amarilla (0-15px)
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(20, 4);
  display.print(">> SYS MONITOR <<");

  // Zona azul (16-63px)
  display.setTextSize(1);
  display.setCursor(15, 25);
  display.println("Conectando...");
  display.setCursor(22, 40);
  display.println("Esperando datos");
  display.display();
  delay(2000);
}

void loop() {
  if (Serial.available() > 0) {
    String data = Serial.readStringUntil('\n');
    int sep = data.indexOf(',');
    cpu = data.substring(0, sep).toInt();
    ram = data.substring(sep + 1).toInt();

    actualizarLEDs();
    actualizarOLED();
  }
}

void actualizarLEDs() {
  int cantidad = map(cpu, 0, 100, 0, 10);
  for (int i = 0; i < 10; i++) {
    digitalWrite(leds[i], i < cantidad ? HIGH : LOW);
  }

  if (cpu > 90) {
    delay(80);
    for (int i = 7; i < 10; i++) digitalWrite(leds[i], LOW);
    delay(80);
    for (int i = 7; i < 10; i++) digitalWrite(leds[i], HIGH);
  }
}

void actualizarOLED() {
  display.clearDisplay();

  // ══════════════════════════════
  // ZONA AMARILLA (filas 0 - 15)
  // ══════════════════════════════

  // Título centrado con bordes
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(14, 4);
  display.print("* PC MONITOR *");

  // Línea inferior del título (justo al borde de la zona azul)
  display.drawLine(0, 15, 128, 15, WHITE);

  // ══════════════════════════════
  // ZONA AZUL (filas 16 - 63)
  // ══════════════════════════════

  // ── CPU ──
  display.setTextSize(1);
  display.setCursor(0, 18);
  display.print("CPU");

  // Número grande de CPU
  display.setTextSize(1);
  if (cpu == 100) {
    display.setCursor(88, 16); // ajuste si es 3 dígitos
  } else {
    display.setCursor(94, 16);
  }
  display.print(cpu);
  display.setTextSize(1);
  display.setCursor(111, 16);
  display.print("%");

  // Barra CPU (entre el label y el número)
  display.drawRoundRect(0, 27, 128, 7, 2, WHITE);
  int barCPU = map(cpu, 0, 100, 0, 124);
  display.fillRoundRect(2, 29, barCPU, 3, 1, WHITE);

  // ── RAM ──
  display.setCursor(0, 38);
  display.setTextSize(1);
  display.print("RAM");

  display.setTextSize(1);
  if (ram == 100) {
    display.setCursor(88, 36);
  } else {
    display.setCursor(94, 36);
  }
  display.print(ram);
  display.setTextSize(1);
  display.setCursor(111, 36);
  display.print("%");

  // Barra RAM
  display.drawRoundRect(0, 47, 128, 7, 2, WHITE);
  int barRAM = map(ram, 0, 100, 0, 124);
  display.fillRoundRect(2, 49, barRAM, 3, 1, WHITE);

  // ── ALERTA CPU > 90% ──
  if (cpu > 90) {
    parpadeo = !parpadeo;
    if (parpadeo) {
      // Caja de alerta en zona azul inferior
      display.fillRoundRect(20, 56, 88, 9, 2, WHITE);
      display.setTextColor(BLACK); // texto negro sobre fondo blanco
      display.setTextSize(1);
      display.setCursor(24, 58);
      display.print("!! CPU CRITICA !!");
      display.setTextColor(WHITE);
    }
  }

  display.display();
}