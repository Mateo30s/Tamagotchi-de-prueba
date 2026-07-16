# Tamagotchi IA con ESP32 y Llama 3.1 👾🤖

Este proyecto es una mascota virtual interactiva (Tamagotchi) moderna. Combina un microcontrolador **ESP32** para la gestión física del hardware con un agente inteligente en **Python** que le otorga personalidad en tiempo real mediante la API de ultra-baja latencia de **Groq (Llama 3.1)**.

## Características 🌟
- **Simulación en Tiempo Real:** Fisiología autónoma (Hambre y Felicidad) que se degrada con el tiempo.
- **Modo Chat Activo:** Presiona un botón físico en tu circuito para abrir el prompt de consola en la PC y hablar libremente con tu mascota.
- **Salida Gráfica:** Expresiones faciales dinámicas renderizadas en pantalla OLED a través del bus SPI nativo.
- **Alertas Sonoras:** Feedback acústico mediante un buzzer activo integrado con micro-pulsos para no aturdir.

---

## Requisitos de Hardware 🛠️
1. **ESP32 Dev Module** (30 o 38 pines)
2. **Pantalla OLED SSD1306 (SPI)** (128x64 píxeles)
3. **Buzzer Activo** (Ej: TMB12A05 de 5V)
4. **2x Pulsadores (Botones)**
5. Cables de conexión y Protoboard o Chasis en Impresión 3D.

### Conexiones sugeridas (ESP32):
- **OLED SPI:** `OLED_DC -> Pin 2`, `OLED_RESET -> Pin 4`, `CS -> Sin conexión` (asociado a GND o puenteado en el driver según hardware).
- **Botón 1 (Chat):** `Pin 13` (con Pull-up interno)
- **Botón 2 (Alimentar):** `Pin 12` (con Pull-up interno)
- **Buzzer Activo:** `Pin 5`

---

## Configuración y Activación 🚀

### Paso 1: Carga de Firmware (Arduino)
1. Instala el entorno **Arduino IDE**.
2. Añade el soporte para placas ESP32 desde las preferencias de tarjetas de Arduino.
3. Desde el Gestor de Librerías, instala las siguientes dependencias:
   - `Adafruit GFX Library`
   - `Adafruit SSD1306`
4. Abre el archivo `firmware.ino` ubicado en este repositorio.
5. Selecciona tu placa ESP32, el puerto COM correcto y sube el código.

### Paso 2: Configuración del Middleware (Python)
1. Asegúrate de tener instalado Python 3.x en tu equipo.
2. Instala las dependencias necesarias mediante tu consola:
   ```bash
   pip install pyserial groq
