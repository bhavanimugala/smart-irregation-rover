


#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------------- LCD ----------------
// Common I2C address: 0x27
// If LCD does not work, try 0x3F

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- Motor Driver Pins ----------------
const uint8_t ENA = 5;
const uint8_t IN1 = 11;
const uint8_t IN2 = 10;
const uint8_t IN3 = 9;
const uint8_t IN4 = 8;
const uint8_t ENB = 6;

// ---------------- Other Components ----------------
const uint8_t RELAY_PIN = 7;
const uint8_t SERVO_PIN = 3;
const uint8_t SOIL_PIN = A0;

// ---------------- Soil Calibration ----------------
int wetADC = 350;
int dryADC = 1023;
int DRY_THRESHOLD = 60;

// ---------------- Motor Settings ----------------
uint16_t stepForwardMs = 3000;
uint8_t motorPWM = 180;

// ---------------- Pump Settings ----------------
const uint16_t pumpDuration = 5000;

// ---------------- Servo Settings ----------------
uint8_t servoUp = 10;
uint8_t servoDown = 95;
uint16_t settleMs = 1500;

Servo soilServo;

// ---------------- LCD Display Function ----------------

void displayMessage(const char *line1, const char *line2) {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print(line1);

  lcd.setCursor(0, 1);
  lcd.print(line2);
}

// ---------------- Motor Stop Function ----------------

void motorsStop() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// ---------------- Motor Forward Function ----------------

void motorsForward(uint8_t pwm, uint16_t ms) {

  displayMessage("Rover Moving", "Forward 3 sec");

  Serial.println(F("Rover Moving Forward"));

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, pwm);
  analogWrite(ENB, pwm);

  delay(ms);

  motorsStop();

  displayMessage("Rover Stopped", "Motor OFF");

  Serial.println(F("Rover Stopped"));

  delay(1000);
}

// ---------------- Soil Dryness Calculation ----------------

int adcToDryness(int adc) {

  long p = map(adc, wetADC, dryADC, 0, 100);

  if (p < 0) p = 0;
  if (p > 100) p = 100;

  return (int)p;
}

// ---------------- Soil Moisture Reading ----------------

int readSoilDryness() {

  displayMessage("Checking Soil", "Sensor Lowering");

  Serial.println(F("Lowering Soil Sensor"));

  soilServo.write(servoDown);

  delay(settleMs);

  displayMessage("Reading Soil", "Please Wait...");

  long sum = 0;

  for (int i = 0; i < 5; i++) {

    sum += analogRead(SOIL_PIN);

    delay(50);
  }

  int adc = sum / 5;

  int dryness = adcToDryness(adc);

  Serial.print(F("Soil ADC: "));
  Serial.println(adc);

  Serial.print(F("Soil Dryness: "));
  Serial.print(dryness);
  Serial.println(F("%"));

  // Display soil reading

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Soil Dryness:");

  lcd.setCursor(0, 1);
  lcd.print(dryness);
  lcd.print("%");

  delay(1500);

  // Raise sensor

  displayMessage("Sensor Raising", "Please Wait...");

  soilServo.write(servoUp);

  delay(1000);

  return dryness;
}

// ---------------- Water Pump Function ----------------

void pumpWater() {

  Serial.println(F("DRY SOIL DETECTED"));
  Serial.println(F("Water Pump ON for 5 Seconds"));

  // Active LOW relay:
  // LOW = Pump ON
  // HIGH = Pump OFF

  displayMessage("Soil is DRY", "Pump Starting");

  delay(1000);

  // Pump ON
  digitalWrite(RELAY_PIN, HIGH);

  // Display pump countdown

  for (int remaining = 5; remaining > 0; remaining--) {

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Watering Soil");

    lcd.setCursor(0, 1);
    lcd.print("Pump ON: ");
    lcd.print(remaining);
    lcd.print(" sec");

    delay(1000);
  }

  // Pump OFF
  digitalWrite(RELAY_PIN, LOW);

  displayMessage("Watering Done", "Pump OFF");

  Serial.println(F("Water Pump OFF"));

  delay(1500);
}

// ---------------- Setup ----------------

void setup() {

  Serial.begin(115200);

  // Initialize LCD

  lcd.init();
  lcd.backlight();

  displayMessage("Smart Irrigation", "Rover Starting");

  delay(2000);

  // Relay initialization
  // Active LOW relay: HIGH = OFF

  digitalWrite(RELAY_PIN, LOW);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  // Configure motor pins

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Stop motors initially

  motorsStop();

  // Attach servo

  soilServo.attach(SERVO_PIN);
  soilServo.write(servoUp);

  displayMessage("System Ready", "Pump Initially OFF");

  Serial.println(F("Smart Irrigation Rover Ready"));
  Serial.println(F("Water Pump Initially OFF"));

  delay(2000);
}

// ---------------- Main Loop ----------------

void loop() {

  // STEP 1: Ensure pump is OFF

  digitalWrite(RELAY_PIN, LOW);

  // STEP 2: Move rover forward for 3 seconds

  Serial.println(F("Step 1: Rover Moving Forward"));

  motorsForward(motorPWM, stepForwardMs);

  // STEP 3: Ensure rover is stopped

  motorsStop();

  // STEP 4: Check soil moisture

  Serial.println(F("Step 2: Checking Soil Moisture"));

  int dryness = readSoilDryness();

  // STEP 5: Check dryness and control pump

  if (dryness >= DRY_THRESHOLD) {

    Serial.println(F("Soil is DRY"));

    pumpWater();

  }
  else {

    // Soil is wet - pump remains OFF

    digitalWrite(RELAY_PIN, LOW);

    displayMessage("Soil is WET", "Pump Remains OFF");

    Serial.println(F("Soil is WET"));
    Serial.println(F("Water Pump Remains OFF"));

    delay(2000);
  }

  // STEP 6: Wait before repeating

  displayMessage("Cycle Complete", "Next Cycle...");

  delay(1200);
}