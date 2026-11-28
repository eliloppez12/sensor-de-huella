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