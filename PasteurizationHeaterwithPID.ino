//KONTROL PID UNTUK HEATER DALAM PASTEURISASI  BERBASIS ARDUINO UNO DAN PROTEUS

#include <SD.h>
#include <PID_v1.h>

#define PIN_INPUT 0
#define PIN_OUTPUT 3
#define IN1 5
#define IN2 6
#define En1 9

//====SD CARD===
int chipSelect = 10;
File file;
String namafile = "file.txt";

//===PID===
double Setpoint, Input, Output;
double Kp = 8.1, Ki = 0.105, Kd = 0.42;
float tempC = 0;
PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, DIRECT);

//=== Timing ===
unsigned long lastSDWriteTime = 0;
unsigned long lastPIDTime = 0;
unsigned long waktu = 0;
const unsigned long sdWriteInterval = 1000;   // tulis ke SD tiap 1 detik
const unsigned long pidInterval = 200;        // sampling PID tiap 200 ms
const unsigned long BacaSD = 300;             //

void setup() {
  Serial.begin(9600);

  // SD CARD init
  pinMode(chipSelect, OUTPUT);
  if (!SD.begin(chipSelect)) {
    Serial.println("could not initialize SD card");
  }

  if (SD.exists(namafile)) {
    Serial.println("File \"file.txt\" sudah ada, file akan dihapus");
    // delay(300);
    if (SD.remove(namafile)) {
      Serial.println("berhasil menghapus file");
    } else {
      Serial.println("tidak dapat menghapus file");
    }
    // delay(600);
  }

  // PID setup
  Setpoint = 70.0;
  myPID.SetMode(AUTOMATIC);
  myPID.SetSampleTime(pidInterval);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(En1, OUTPUT);
  // digitalWrite(IN1, HIGH);
  // digitalWrite(IN2, LOW);
  // analogWrite(EnA, 255);

    tempC = analogRead(PIN_INPUT) * 0.0048828125 * 100;
    Input = tempC;
    myPID.Compute();
    analogWrite(PIN_OUTPUT, Output);
    Serial.print("Suhu = ");
    Serial.println(tempC);
}

void loop() {
  unsigned long now = millis();
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(En1, 255);

  // === PID Control ===
  if (now - lastPIDTime >= pidInterval) {
    lastPIDTime = now;
    tempC = analogRead(PIN_INPUT) * 0.0048828125 * 100;
    Input = tempC;
    myPID.Compute();
    analogWrite(PIN_OUTPUT, Output);
    Serial.print("Suhu = ");
    Serial.println(tempC);
  }

  // === SD Logging ===
  if (now - lastSDWriteTime >= sdWriteInterval) {
    lastSDWriteTime = now;
    waktu = millis() / 1000;
    file = SD.open(namafile, FILE_WRITE);
    if (file) {
      file.print("Waktu = ");
      file.print(waktu);
      file.print("s || ");
      file.print("Suhu = ");
      file.println(tempC);
      file.close();
    } else {
      Serial.println("tidak bisa menulis pada file");
    }

    file = SD.open(namafile, FILE_READ);
    if (file) {
      Serial.println("---Isi File---");
      char character;
      while (file.available()) {
        character = file.read();
        Serial.print(character);
      }
      file.close();
      Serial.println("---Selesai---");
    } else {
      Serial.println("tidak bisa membaca file");
    }
    Serial.write(12); // clear screen
  }
}