#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// Functional prototype: four analog inputs, five PWM actuators.
// Arduino UNO: A4=SDA and A5=SCL. A3 commands two servos.
Adafruit_PWMServoDriver controlador;
const int NUM_DEDOS = 4;
const int PINES_FLEX[NUM_DEDOS] = {A0, A1, A2, A3};
const int NUM_SERVOS = 5;
const uint8_t CANALES[NUM_SERVOS] = {4, 5, 6, 7, 8};
const int FLEX_DE_SERVO[NUM_SERVOS] = {3, 0, 1, 2, 3};

// Command limits from the supplied firmware; NOT measured joint angles.
// Verify actual mechanical limits before operating the assembled prototype.
const int ANGULO_ABIERTO = 0;
const int ANGULO_CERRADO = 180;
const int PULSO_MIN = 110;
const int PULSO_MAX = 510;
const float DIFERENCIA_MINIMA = 20;

float lecturaRecto[NUM_DEDOS];
float lecturaDoblado[NUM_DEDOS];
float lecturaFiltrada[NUM_DEDOS];
int anguloActual[NUM_DEDOS]; // Last commanded value, not measured feedback.
int anguloObjetivo[NUM_DEDOS];
bool rectoCapturado = false;
bool calibrado = false;
unsigned long ultimaLectura = 0;
unsigned long ultimoMovimiento = 0;
unsigned long ultimoReporte = 0;

// Route one control input to its assigned actuator(s).
void escribirServo(int dedo, int angulo) {
  int pulso = map(angulo, 0, 180, PULSO_MIN, PULSO_MAX);
  for (int s = 0; s < NUM_SERVOS; s++) {
    if (FLEX_DE_SERVO[s] == dedo) {
      controlador.setPWM(CANALES[s], 0, pulso);
    }
  }
}

// Discard the first ADC reading after selecting an input.
int leerFlex(int dedo) {
  analogRead(PINES_FLEX[dedo]);
  return analogRead(PINES_FLEX[dedo]);
}

// Capture 100 samples for each calibration endpoint.
void capturarPromedios(float destino[]) {
  const int muestras = 100;
  long suma[NUM_DEDOS] = {0, 0, 0, 0};
  for (int i = 0; i < muestras; i++) {
    for (int d = 0; d < NUM_DEDOS; d++) {
      suma[d] += leerFlex(d);
    }
    delay(3);
  }
  for (int d = 0; d < NUM_DEDOS; d++) {
    destino[d] = (float)suma[d] / muestras;
    Serial.print("  Flex ");
    Serial.print(d + 1);
    Serial.print(": ");
    Serial.println(destino[d], 2);
  }
}

// Two-point linear interpolation, not a multipoint regression.
int convertirAAngulo(int dedo, float lectura) {
  float proporcion = (lectura - lecturaRecto[dedo]) /
                     (lecturaDoblado[dedo] - lecturaRecto[dedo]);
  proporcion = constrain(proporcion, 0.0, 1.0);
  return ANGULO_ABIERTO +
         (int)(proporcion * (ANGULO_CERRADO - ANGULO_ABIERTO));
}

void terminarCalibracion() {
  bool correcto = true;
  for (int d = 0; d < NUM_DEDOS; d++) {
    if (abs(lecturaDoblado[d] - lecturaRecto[d]) < DIFERENCIA_MINIMA) {
      correcto = false;
      Serial.print("El flex ");
      Serial.print(d + 1);
      Serial.println(" casi no cambio; revisa su divisor y repite C.");
    }
  }
  calibrado = correcto;
  if (!calibrado) return;
  for (int d = 0; d < NUM_DEDOS; d++) {
    anguloActual[d] = ANGULO_ABIERTO;
    escribirServo(d, anguloActual[d]);
    lecturaFiltrada[d] = leerFlex(d);
    anguloObjetivo[d] = convertirAAngulo(d, lecturaFiltrada[d]);
  }
  Serial.println("Calibracion lista. Mueve los flex para probar.");
}

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(100);
  Wire.begin();
  controlador.begin();
  controlador.setPWMFreq(50);
  for (int d = 0; d < NUM_DEDOS; d++) {
    lecturaFiltrada[d] = leerFlex(d);
    anguloActual[d] = ANGULO_ABIERTO;
    anguloObjetivo[d] = ANGULO_ABIERTO;
  }
  Serial.println("Flex en A0 a A3; servos en canales 4 a 8.");
  Serial.println("Con los 4 flex rectos, envia R.");
  Serial.println("Luego doblalos los 4 y envia C.");
  Serial.println("Monitor Serie: 9600 baudios, Nueva linea.");
}

void loop() {
  // Serial commands for two-point calibration.
  if (Serial.available()) {
    String comando = Serial.readStringUntil('\n');
    comando.trim();
    comando.toUpperCase();
    if (comando == "R") {
      calibrado = false;
      Serial.println("Capturando flex rectos; mantenlos quietos...");
      capturarPromedios(lecturaRecto);
      rectoCapturado = true;
      Serial.println("Ahora dobla los 4 flex y envia C.");
    } else if (comando == "C") {
      if (!rectoCapturado) {
        Serial.println("Primero manten los flex rectos y envia R.");
      } else {
        Serial.println("Capturando flex doblados; mantenlos quietos...");
        capturarPromedios(lecturaDoblado);
        terminarCalibracion();
      }
    }
  }
  unsigned long ahora = millis();
  // Nominal sampling interval: 10 ms. Exponential filter alpha = 0.2.
  if (ahora - ultimaLectura >= 10) {
    ultimaLectura = ahora;
    for (int d = 0; d < NUM_DEDOS; d++) {
      lecturaFiltrada[d] = lecturaFiltrada[d] * 0.8 + leerFlex(d) * 0.2;
      if (calibrado) {
        anguloObjetivo[d] = convertirAAngulo(d, lecturaFiltrada[d]);
      }
    }
  }
  // Limit command slew to 1 degree per 20 ms (nominal 50 deg/s).
  if (calibrado && ahora - ultimoMovimiento >= 20) {
    ultimoMovimiento = ahora;
    for (int d = 0; d < NUM_DEDOS; d++) {
      if (anguloActual[d] < anguloObjetivo[d]) {
        anguloActual[d]++;
        escribirServo(d, anguloActual[d]);
      } else if (anguloActual[d] > anguloObjetivo[d]) {
        anguloActual[d]--;
        escribirServo(d, anguloActual[d]);
      }
    }
  }
  // Diagnostic output: filtered ADC and target command, not joint feedback.
  if (ahora - ultimoReporte >= 300) {
    ultimoReporte = ahora;
    for (int d = 0; d < NUM_DEDOS; d++) {
      Serial.print("F");
      Serial.print(d + 1);
      Serial.print(": ");
      Serial.print(lecturaFiltrada[d], 0);
      Serial.print(" -> ");
      Serial.print(anguloObjetivo[d]);
      Serial.print("   ");
    }
    Serial.println();
  }
}
