// Gyro test for the MPU-6500 (GY-6500), wired the same way as in the drone (SPI)
// Works on a regular ESP32 and on the XIAO ESP32-C3. It picks the right pins by itself.
//Written by Abtahi Wasi assited by Claude
// Formated and Debugged by Claude

#include <SPI.h>

#if defined(CONFIG_IDF_TARGET_ESP32C3)
  // XIAO ESP32-C3
  const int PIN_SCL = 6;    // gyro SCL -> D4
  const int PIN_SDA = 7;    // gyro SDA -> D5
  const int PIN_AD0 = 20;   // gyro AD0 -> D7
  const int PIN_NCS = 21;   // gyro NCS -> D6
#else
  // Regular ESP32
  const int PIN_SCL = 18;   // gyro SCL -> GPIO 18
  const int PIN_SDA = 23;   // gyro SDA -> GPIO 23
  const int PIN_AD0 = 19;   // gyro AD0 -> GPIO 19
  const int PIN_NCS = 5;    // gyro NCS -> GPIO 5
#endif

SPISettings gyroSpeed(1000000, MSBFIRST, SPI_MODE3);

void writeRegister(uint8_t reg, uint8_t value) {
  SPI.beginTransaction(gyroSpeed);
  digitalWrite(PIN_NCS, LOW);
  SPI.transfer(reg);
  SPI.transfer(value);
  digitalWrite(PIN_NCS, HIGH);
  SPI.endTransaction();
}

void readRegisters(uint8_t reg, uint8_t *data, int count) {
  SPI.beginTransaction(gyroSpeed);
  digitalWrite(PIN_NCS, LOW);
  SPI.transfer(reg | 0x80);            // 0x80 means "read"
  for (int i = 0; i < count; i++) {
    data[i] = SPI.transfer(0);
  }
  digitalWrite(PIN_NCS, HIGH);
  SPI.endTransaction();
}

int16_t joinBytes(uint8_t high, uint8_t low) {
  return (int16_t)(((uint16_t)high << 8) | low);
}

void startGyro() {
  writeRegister(0x6B, 0x80);           // reset
  delay(100);
  writeRegister(0x6B, 0x01);           // wake up
  writeRegister(0x6A, 0x10);           // use SPI only
  delay(50);
  writeRegister(0x1B, 0x18);           // gyro range: 2000 degrees per second
  writeRegister(0x1C, 0x10);           // accelerometer range: 8 g
  delay(50);
}

void setup() {
  pinMode(PIN_NCS, OUTPUT);
  digitalWrite(PIN_NCS, HIGH);
  Serial.begin(115200);
  delay(2000);
  SPI.begin(PIN_SCL, PIN_AD0, PIN_SDA, PIN_NCS);
  startGyro();
}

void loop() {
  uint8_t id = 0;
  readRegisters(0x75, &id, 1);         // every chip has an ID number

  if (id == 0x00 || id == 0xFF) {
    Serial.println("No answer from the gyro. Check the 6 wires.");
    delay(1000);
    startGyro();
    return;
  }

  uint8_t d[14];
  readRegisters(0x3B, d, 14);
  float ax = joinBytes(d[0], d[1]) / 4096.0;     // in g (1 g = gravity)
  float ay = joinBytes(d[2], d[3]) / 4096.0;
  float az = joinBytes(d[4], d[5]) / 4096.0;
  float gx = joinBytes(d[8], d[9]) / 16.4;       // in degrees per second
  float gy = joinBytes(d[10], d[11]) / 16.4;
  float gz = joinBytes(d[12], d[13]) / 16.4;

  Serial.printf("ID 0x%02X%s | tilt X %5.2f  Y %5.2f  Z %5.2f | spin X %6.0f  Y %6.0f  Z %6.0f\n",
                id, id == 0x70 ? " (MPU-6500)" : "", ax, ay, az, gx, gy, gz);
  delay(200);
}
