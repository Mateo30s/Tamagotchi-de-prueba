#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define ANCHO_PANTALLA 128
#define ALTO_PANTALLA 64

// Configuración de Pines SPI para Pantalla OLED en ESP32[cite: 3]
#define OLED_DC     2
#define OLED_RESET  4
#define OLED_CS    -1 

Adafruit_SSD1306 display(ANCHO_PANTALLA, ALTO_PANTALLA, &SPI, OLED_DC, OLED_RESET, OLED_CS);

// Pines de entrada y salida[cite: 3]
const int PIN_BOTON1 = 13;
const int PIN_BOTON2 = 12;
const int PIN_BUZZER = 5; 

int estadoBoton1Previo = HIGH;
int estadoBoton2Previo = HIGH;

String caraActual = "(o_o)"; 
String textoActual = "ESPERANDO...";

// Función para emitir tonos acústicos controlados[cite: 3]
void hacerBeep(int duracion, int repeticiones) {
  for(int i = 0; i < repeticiones; i++) {
    digitalWrite(PIN_BUZZER, HIGH);
    delay(duracion);
    digitalWrite(PIN_BUZZER, LOW);
    if(i < repeticiones - 1) delay(50); 
  }
}

void actualizarPantalla() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2); 
  display.setCursor(25, 5);
  display.println(caraActual);
  display.drawFastHLine(0, 25, 128, SSD1306_WHITE);
  display.setTextSize(1); 
  display.setCursor(0, 32);
  display.println(textoActual);
  display.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BOTON1, INPUT_PULLUP);
  pinMode(PIN_BOTON2, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT); 
  
  digitalWrite(PIN_BUZZER, LOW);

  if(!display.begin(SSD1306_SWITCHCAPVCC)) { 
    for(;;); 
  }

  hacerBeep(80, 2); // Sonido de inicio exitoso[cite: 3]
  actualizarPantalla();
}

void loop() {
  int lecturaBoton1 = digitalRead(PIN_BOTON1);
  int lecturaBoton2 = digitalRead(PIN_BOTON2);

  // Botón 1: Envía señal a Python para activar el prompt de consola[cite: 3]
  if (lecturaBoton1 == LOW && estadoBoton1Previo == HIGH) {
    Serial.println("PRESIONO_BOTON_1");
    hacerBeep(10, 1); // Click acústico corto[cite: 3]
    delay(200);
  }
  estadoBoton1Previo = lecturaBoton1;

  // Botón 2: Alimenta al Tamagotchi localmente[cite: 3]
  if (lecturaBoton2 == LOW && estadoBoton2Previo == HIGH) {
    caraActual = "(^O^)"; 
    textoActual = "*NOM NOM NOM*";
    actualizarPantalla();
    Serial.println("PRESIONO_BOTON_2");
    hacerBeep(60, 3); // Melodía de comida[cite: 3]
    delay(200);
  }
  estadoBoton2Previo = lecturaBoton2;

  // Escuchar respuestas de Python[cite: 3]
  if (Serial.available() > 0) {
    String respuestaIA = Serial.readStringUntil('\n');
    respuestaIA.trim();

    if (respuestaIA.length() > 0) {
      if (respuestaIA.indexOf("hambre") >= 0 || respuestaIA.indexOf("comida") >= 0) {
        caraActual = "(>_<)";  
        hacerBeep(150, 2); 
      } else if (respuestaIA.indexOf("Gracias") >= 0 || respuestaIA.indexOf("rico") >= 0) {
        caraActual = "(^__^)"; 
      } else {
        caraActual = "(o_o)";  
        hacerBeep(15, 1); 
      }
      
      textoActual = respuestaIA;
      actualizarPantalla();
    }
  }
  delay(20);
}