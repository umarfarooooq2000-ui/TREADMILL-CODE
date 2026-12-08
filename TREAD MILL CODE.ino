/*
  ESP32 + RS485 Treadmill -> Serial Monitor Commands
  WALK/RUN -> *A# ONCE
  STOP     -> *S# ONCE
  UART2 on GPIO 16 (RX2) & GPIO 17 (TX2) @ 9600 baud
*/

#define RX2_PIN 16
#define TX2_PIN 17
#define DE_RE_PIN 4     // If your RS485 has DE/RE use 4, if AUTO module set to -1
#define TREADMILL_BAUD 9600
#define STOP_TIMEOUT_MS 2000  // Time to decide STOPPED

HardwareSerial RS485Serial(2); // UART2

unsigned long lastDataTime = 0;
bool isRunning = false;

void setup() {
  Serial.begin(115200);
  delay(1000);

  if (DE_RE_PIN != -1) {
    pinMode(DE_RE_PIN, OUTPUT);
    digitalWrite(DE_RE_PIN, LOW); // Receive mode
  }

  RS485Serial.begin(TREADMILL_BAUD, SERIAL_8N1, RX2_PIN, TX2_PIN);
  Serial.println("Ready. Listening on UART2 (16,17) @ 9600...");
}

void loop() {
  bool dataReceived = false;
  
  while (RS485Serial.available()) {
    RS485Serial.read();
    dataReceived = true;
  }

  // WALK/RUN detected - print *A# ONCE
  if (dataReceived) {
    lastDataTime = millis();
    if (!isRunning) {
      isRunning = true;
      Serial.println("*A#");
    }
  }

  // STOP detected - print *S# ONCE (after 2 sec no data)
  if (isRunning && (millis() - lastDataTime > STOP_TIMEOUT_MS)) {
    isRunning = false;
    Serial.println("*S#");
  }
}