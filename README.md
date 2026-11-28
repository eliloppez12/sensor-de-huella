# 🔐 Simulador de Detector de Huella Digital con Arduino

Proyecto que **simula el funcionamiento de un lector de huellas dactilares** usando dos pulsadores y dos LEDs. Un pulsador representa una huella válida (acceso concedido) y el otro una huella inválida (acceso denegado). El resultado se indica con LEDs y mensajes por el monitor serie.

---

## 📋 Descripción

En lugar de usar un sensor de huellas real, el proyecto reproduce su lógica de control:

- **Huella válida** → se enciende el LED verde y se muestra *"Acceso permitido"*.
- **Huella inválida** → se enciende el LED rojo y se muestra *"Acceso denegado"*.

Es ideal para practicar entradas digitales, salidas, comunicación serie y para prototipar sistemas de control de acceso antes de integrar un sensor real.

---

## 🧰 Componentes

| Cantidad | Componente |
|:--------:|------------|
| 1 | Placa Arduino |
| 2 | Pulsadores |
| 1 | LED verde |
| 1 | LED rojo |
| 2 | Resistencias (220 Ω recomendadas, una por LED) |
| 1 | Protoboard |
| — | Cables de conexión |

---

## 🔌 Conexiones

| Elemento | Pin Arduino | Notas |
|----------|:-----------:|-------|
| Pulsador "Huella válida" | `2` | Entre el pin y GND (usa `INPUT_PULLUP`) |
| Pulsador "Huella inválida" | `3` | Entre el pin y GND (usa `INPUT_PULLUP`) |
| LED verde | `8` | Con resistencia en serie hacia GND |
| LED rojo | `9` | Con resistencia en serie hacia GND |

> **Nota:** como los pulsadores usan la resistencia *pull-up* interna, no necesitan resistencias externas. El pin lee `LOW` cuando el botón está presionado.

---

## ⚙️ Funcionamiento

1. Al iniciar, el programa abre la comunicación serie a **9600 baudios** y muestra un mensaje de bienvenida.
2. En el bucle principal se leen continuamente los dos pulsadores.
3. Si se presiona el **pulsador del pin 2**, se ejecuta `accesoConcedido()`: LED verde encendido durante 1,5 s.
4. Si se presiona el **pulsador del pin 3**, se ejecuta `accesoDenegado()`: LED rojo encendido durante 1,5 s.
5. Se agrega una pausa de 400 ms después de cada pulsación para evitar lecturas repetidas.

---

## 🖥️ Salida por el monitor serie

```
Simulador de detector de huella listo.
Boton Pin 2: Huella valida | Boton Pin 3: Huella invalida
Huella detectada -> ID #1 (Acceso permitido)
Huella no registrada (Acceso denegado)
```

---

## 🚀 Cómo usarlo

1. Armá el circuito según la tabla de conexiones.
2. Abrí el código en el **Arduino IDE**.
3. Seleccioná tu placa y el puerto correcto en el menú *Herramientas*.
4. Cargá el programa en la placa.
5. Abrí el **Monitor Serie** a `9600` baudios.
6. Presioná los pulsadores y observá los LEDs y los mensajes.

---

## 💻 Código

```cpp
const int PIN_HUELLA_OK  = 2;
const int PIN_HUELLA_ERR = 3;
const int PIN_LED_VERDE  = 8;
const int PIN_LED_ROJO   = 9;

void setup() {
  Serial.begin(9600);
  pinMode(PIN_HUELLA_OK, INPUT_PULLUP);
  pinMode(PIN_HUELLA_ERR, INPUT_PULLUP);
  pinMode(PIN_LED_VERDE, OUTPUT);
  pinMode(PIN_LED_ROJO, OUTPUT);

  Serial.println("Simulador de detector de huella listo.");
  Serial.println("Boton Pin 2: Huella valida | Boton Pin 3: Huella invalida");
}

void loop() {
  if (digitalRead(PIN_HUELLA_OK) == LOW) {
    accesoConcedido();
    delay(400);
  }

  if (digitalRead(PIN_HUELLA_ERR) == LOW) {
    accesoDenegado();
    delay(400);
  }
}

void accesoConcedido() {
  Serial.println("Huella detectada -> ID #1 (Acceso permitido)");
  digitalWrite(PIN_LED_VERDE, HIGH);
  digitalWrite(PIN_LED_ROJO, LOW);
  delay(1500);
  digitalWrite(PIN_LED_VERDE, LOW);
}

void accesoDenegado() {
  Serial.println("Huella no registrada (Acceso denegado)");
  digitalWrite(PIN_LED_ROJO, HIGH);
  digitalWrite(PIN_LED_VERDE, LOW);
  delay(1500);
  digitalWrite(PIN_LED_ROJO, LOW);
}
```

---

## 🔮 Posibles mejoras

- Reemplazar los pulsadores por un sensor de huellas real (por ejemplo, AS608 o R307).
- Agregar un buzzer para indicar acceso permitido o denegado con sonido.
- Controlar una cerradura mediante un relé o un servomotor.
- Registrar varios usuarios con distintos ID.
- Reemplazar `delay()` por `millis()` para no bloquear la lectura de los botones.