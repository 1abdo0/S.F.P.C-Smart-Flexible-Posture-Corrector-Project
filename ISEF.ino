// Pin Definitions
const int solenoidPin = 4;  // Output pin for solenoid
const int emgPin = A0;      // Input pin for EMG sensor
const int motor1Pin = 8;    // Pin controlling motor 1
const int motor2Pin = 9;    // Pin controlling motor 2

// Timing Variables
const unsigned long motorRunTime = 1000;      // 1 second runtime for motors
const unsigned long cooldownPeriod = 15000;  // Cooldown period to prevent frequent activations

unsigned long lastActivationTime = 0;  // To track the last activation time
unsigned long motorStartTime = 0;      // To track motor runtime
bool motorsRunning = false;            // Flag for motor activation

void setup() {
  // Set up pins as outputs
  pinMode(solenoidPin, OUTPUT);
  pinMode(motor1Pin, OUTPUT);
  pinMode(motor2Pin, OUTPUT);

  // Ensure all outputs are initially off
  digitalWrite(solenoidPin, LOW);
  digitalWrite(motor1Pin, LOW);
  digitalWrite(motor2Pin, LOW);

  // Begin serial communication
  Serial.begin(115200);
}

void loop() {
  // Read EMG sensor value
  int emgValue = analogRead(emgPin);

  // Print the EMG value for debugging
  Serial.println(emgValue);

  // Check if EMG value is exactly 1023
  if (emgValue == 1023) {
    // Check if cooldown period has passed
    if (millis() - lastActivationTime >= cooldownPeriod) {
      // Activate solenoid
      digitalWrite(solenoidPin, HIGH);

      // Activate motors
      digitalWrite(motor1Pin, HIGH);
      digitalWrite(motor2Pin, HIGH);
      motorsRunning = true;
      motorStartTime = millis();  // Start motor runtime tracking

      lastActivationTime = millis();  // Update last activation time
    }
  }

  // Turn off motors after motorRunTime duration
  if (motorsRunning && (millis() - motorStartTime >= motorRunTime)) {
    digitalWrite(motor1Pin, LOW);
    digitalWrite(motor2Pin, LOW);
    motorsRunning = false;  // Stop motor tracking
  }

  // Turn off solenoid after motor runtime for synchronization
  if (digitalRead(solenoidPin) == HIGH && !motorsRunning) {
    digitalWrite(solenoidPin, LOW);  // Turn off solenoid
  }

  delay(100);  // Small delay to stabilize readings
}
