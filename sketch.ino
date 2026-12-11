
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

// Capteurs
#define TRIG_PIN 5
#define ECHO_PIN 18
#define MIC_PIN 34

// Alertes
#define LED_RED 25
#define BUZZER 27

// Driver L298N
#define IN1 16
#define IN2 17
#define IN3 32
#define IN4 33
#define ENA 13
#define ENB 14

#define OBSTACLE_DISTANCE 20

int prediction = 3;

const char* classes[] = {
  "Tapotements humains",
  "Grattements",
  "Vibrations mecaniques",
  "Bruits ambiants",
  "AUTRE"
};

unsigned long lastDisplay = 0;

void avancer() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  digitalWrite(ENA, HIGH);
  digitalWrite(ENB, HIGH);
}

void arreter() {
  digitalWrite(ENA, LOW);
  digitalWrite(ENB, LOW);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void alerte(bool active) {
  digitalWrite(LED_RED, active);

  if (active) {
    tone(BUZZER, 1000);
  } else {
    noTone(BUZZER);
  }
}

float lireDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duree =
    pulseIn(ECHO_PIN, HIGH, 30000);

  if (duree == 0) return -1;

  return duree * 0.0343 / 2.0;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(MIC_PIN, INPUT);

  pinMode(LED_RED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  arreter();
  alerte(false);

  if (!mpu.begin()) {
    Serial.println("Erreur MPU6050");
    while (true) delay(100);
  }

  Serial.println("========================");
  Serial.println("ECHO - Simulation S4");
  Serial.println("IA simulee manuellement");
  Serial.println("========================");

  Serial.println("0 : Tapotements");
  Serial.println("1 : Grattements");
  Serial.println("2 : Vibrations mecaniques");
  Serial.println("3 : Bruits ambiants");
  Serial.println("4 : AUTRE");
}

void loop() {

  while (Serial.available()) {
    char c = Serial.read();

    if (c >= '0' && c <= '4') {
      prediction = c - '0';
    }
  }

  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  float distance = lireDistance();
  int son = analogRead(MIC_PIN);

  unsigned long debut = micros();

  bool presence =
    prediction == 0 || prediction == 1;

  const char* etat;

  if (presence) {
    arreter();
    alerte(true);
    etat = "ALERTE PRESENCE POTENTIELLE";
  }

  else if (distance < 0 ||
           distance <= OBSTACLE_DISTANCE) {
    arreter();
    alerte(false);
    etat = "ARRET SECURITE";
  }

  else {
    avancer();
    alerte(false);
    etat = "EXPLORATION";
  }

  unsigned long tempsCommande =
    micros() - debut;

  if (millis() - lastDisplay >= 1000) {

    lastDisplay = millis();

    Serial.println("------------------------");

    Serial.print("Acceleration X : ");
    Serial.println(a.acceleration.x);

    Serial.print("Acceleration Y : ");
    Serial.println(a.acceleration.y);

    Serial.print("Acceleration Z : ");
    Serial.println(a.acceleration.z);

    Serial.print("Son simule : ");
    Serial.println(son);

    Serial.print("Distance : ");
    Serial.print(distance);
    Serial.println(" cm");

    Serial.print("Classe IA simulee : ");
    Serial.println(classes[prediction]);

    Serial.print("Etat : ");
    Serial.println(etat);

    Serial.print("Temps commande : ");
    Serial.print(tempsCommande);
    Serial.println(" us");
  }

  delay(50);
}
