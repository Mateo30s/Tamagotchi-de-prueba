import os
import serial
import time
from datetime import datetime
from groq import Groq

# Configuración del Puerto Serial (Cambiar según tu sistema)[cite: 3]
PUERTO_COM = 'COM3' 

try:
    esp32 = serial.Serial(port=PUERTO_COM, baudrate=115200, timeout=1)
    time.sleep(2) 
    print(f"✔ Conexión exitosa en el puerto {PUERTO_COM}")
except Exception as e:
    print(f"❌ Error: No se pudo abrir el puerto {PUERTO_COM}. Verifica tu conexión.")
    exit()

# Carga de API Key segura mediante variables de entorno
api_key = os.environ.get("GROQ_API_KEY")

if not api_key:
    print("❌ Error: No se encontró la variable de entorno GROQ_API_KEY.")
    print("Por favor, configúrala antes de ejecutar este script.")
    exit()

client = Groq(api_key=api_key)

# Variables del ciclo biológico[cite: 3]
hambre = 50
felicidad = 50
ultimo_update = time.time()

def enviar_a_pantalla(texto):
    print(f"Tamagotchi dice: {texto}")
    # Limpieza de caracteres latinos especiales para evitar fallos de renderizado en la OLED[cite: 3]
    texto = texto.replace("¡", "").replace("!", "").replace("¿", "").replace("?", "")
    texto = texto.replace("á", "a").replace("é", "e").replace("í", "i").replace("ó", "o").replace("ú", "u")
    esp32.write(f"{texto}\n".encode('utf-8'))

print("\n--- TAMAGOTCHI CON MODO CHAT EN VIVO ACTIVADO ---")
print("-> Presiona el BOTÓN 1 en tu circuito físico para hablar con el Tamagotchi.")

while True:
    # 1. Simulación del metabolismo en tiempo real (Cada 30 segundos)[cite: 3]
    ahora = time.time()
    if ahora - ultimo_update > 30:
        hambre = min(100, hambre + 5)
        felicidad = max(0, felicidad - 2)
        ultimo_update = ahora
        if hambre > 80:
            enviar_a_pantalla("Tengo mucha hambre!")
        print(f"\n[Metabolismo] -> Hambre: {hambre}%, Felicidad: {felicidad}%")

    # 2. Lectura de eventos seriales del ESP32[cite: 3]
    if esp32.in_waiting > 0:
        lectura = esp32.readline().decode('utf-8', errors='ignore').strip()
        
        # Iniciar conversación interactiva
        if lectura == "PRESIONO_BOTON_1":
            hora_actual = datetime.now().strftime("%H:%M")
            
            print("\n==========================================")
            print(f" Estado Actual -> Hambre: {hambre}% | Felicidad: {felicidad}%")
            
            mensaje_usuario = input("Escribe tu mensaje a la mascota: ")
            print("Pensando...")
            
            instrucciones = (
                f"Eres un Tamagotchi virtual interactivo. Hora actual: {hora_actual}. "
                f"Tu estado actual es Hambre: {hambre}% y Felicidad: {felicidad}%. "
                "Responde de forma ingeniosa, juguetona y muy corta (máximo una línea). No uses tildes ni signos especiales."
            )
            
            try:
                completion = client.chat.completions.create(
                    model="llama-3.1-8b-instant",
                    messages=[
                        {"role": "system", "content": instrucciones},
                        {"role": "user", "content": mensaje_usuario}
                    ],
                    max_tokens=50,
                    temperature=0.8
                )
                respuesta_ia = completion.choices[0].message.content.strip()
                enviar_a_pantalla(respuesta_ia)
            except Exception as e:
                print(f"❌ Error al conectar con Groq: {e}")
            print("==========================================\n")
            
        # Acción física de alimentar
        elif lectura == "PRESIONO_BOTON_2":
            hambre = max(0, hambre - 20)
            felicidad = min(100, felicidad + 10)
            enviar_a_pantalla("Gracias, que rico")
            print(f"\n[Acción] -> Alimento recibido. Nuevo Hambre: {hambre}%")

    time.sleep(0.1)