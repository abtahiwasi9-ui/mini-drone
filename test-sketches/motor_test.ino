// Mini drone motor test for the XIAO ESP32-C3
// Spins motors 1 to 4 one at a time, so you can check the wiring.
//
// TAKE THE PROPS OFF before running this on the real drone.

// These are GPIO numbers. The label printed on the XIAO is in the comment.
const int MOTOR_PIN[4] = {
  3,    // motor 1 = D1
  4,    // motor 2 = D2
  5,    // motor 3 = D3
  10    // motor 4 = D10
};

const int TEST_POWER = 80;        // 0 = off, 255 = full power. 80 is about 30%.
const int SPIN_TIME  = 2000;      // how long each motor runs, in milliseconds
const int PAUSE_TIME = 1000;      // rest between motors, in milliseconds

void allMotorsOff() {
  for (int i = 0; i < 4; i++) {
    analogWrite(MOTOR_PIN[i], 0);
  }
}

void spinMotor(int i) {
  Serial.print("Motor ");
  Serial.print(i + 1);
  Serial.println(" ON");

  // Speed up gently so the battery doesn't get a sudden jolt.
  for (int power = 0; power <= TEST_POWER; power += 5) {
    analogWrite(MOTOR_PIN[i], power);
    delay(20);
  }

  delay(SPIN_TIME);

  analogWrite(MOTOR_PIN[i], 0);
  Serial.print("Motor ");
  Serial.print(i + 1);
  Serial.println(" off");
}

void setup() {
  // Turn every motor off before doing anything else.
  for (int i = 0; i < 4; i++) {
    pinMode(MOTOR_PIN[i], OUTPUT);
    digitalWrite(MOTOR_PIN[i], LOW);
  }
  allMotorsOff();

  Serial.begin(115200);
  delay(3000);                    // time to let go of the drone
  Serial.println("Motor test starting. Props off!");
}

void loop() {
  for (int i = 0; i < 4; i++) {
    spinMotor(i);
    delay(PAUSE_TIME);
  }

  Serial.println("Round finished. Starting again in 3 seconds.");
  delay(3000);
}
