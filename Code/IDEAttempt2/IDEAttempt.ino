#include <PID_v1.h>

// Pin definitions
const int ENCODER_A = 2;     // Encoder Channel A
const int ENCODER_B = 3;     // Encoder Channel B
const int MOTOR_IN1 = 30;     // Motor Driver IN1
const int MOTOR_IN2 = 31;    // Motor Driver IN2
const int MOTOR_PWM = 5;    // Motor Driver PWM
const double DEADBAND = 20.0; // Adjust this value as needed

// Pin definitions
const int STEP_PIN = 8;
const int DIR_PIN = 9;
const int STEP_PIN2 = 12;
const int DIR_PIN2 = 13;

// Motor control variables
volatile long currentPosition = 0; // Current step position
volatile long stepperTargetPosition = 0;  // Target step position
volatile bool stepState = false;   // State of the step pin
const int LIMIT_SWITCH_PIN = 18; // External interrupt pin

// Timer configuration variables
const int STEPS_PER_REV = 200;       // Steps per revolution (depends on stepper motor)
const int MICROSECONDS_PER_STEP = 1; // Time between steps in microseconds

// Encoder variables
volatile long encoderCount = 0;
int encoderLastState = 0;

// PID variables
double pidSetpoint = 0;         // Desired position
double input = 0;            // Current position
double output = 0;           // PID output
double Kp = 1.0, Ki = 0, Kd = .01; // PID constants

// Create PID controller
PID myPID(&input, &output, &pidSetpoint, Kp, Ki, Kd, DIRECT);

void setup() {
  // Serial monitor and plotter
  Serial.begin(9600);
  Serial.println("Setpoint Input: Use Serial Monitor. Plot: View Serial Plotter");

  // Configure the limit switch pin with an internal pull-up resistor
  pinMode(LIMIT_SWITCH_PIN, INPUT_PULLUP);

  // Attach external interrupt to the pin
  attachInterrupt(digitalPinToInterrupt(LIMIT_SWITCH_PIN), limitSwitchISR, FALLING);


  // Set up encoder pins
  pinMode(ENCODER_A, INPUT);
  pinMode(ENCODER_B, INPUT);
  attachInterrupt(digitalPinToInterrupt(ENCODER_A), encoderISR, CHANGE);

  // Set up motor driver pins
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);
  pinMode(MOTOR_PWM, OUTPUT);

  // Initialize PID controller
  myPID.SetMode(AUTOMATIC);
  myPID.SetOutputLimits(-255, 255); // Control range for PWM
  myPID.SetSampleTime(10);         // Update interval in ms

  Serial.println("Enter target position:");

  // Configure motor pins
  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(STEP_PIN2, OUTPUT);
  pinMode(DIR_PIN2, OUTPUT);

  // Initialize step pin to LOW
  digitalWrite(STEP_PIN, LOW);
  digitalWrite(STEP_PIN2, LOW);

  // Timer interrupt for stepper motor (using Timer4)
  cli();  // Disable global interrupts
  TCCR4A = 0;  // Clear Timer4 control register A
  TCCR4B = 0;  // Clear Timer4 control register B
  TCNT4 = 0;   // Initialize the Timer4 counter
  OCR4A = MICROSECONDS_PER_STEP / 0.0625;  // Match value for 256 prescaler
  TCCR4B |= (1 << WGM12);  // Set Timer4 to CTC mode
  TCCR4B |= (1 << CS12);   // Set prescaler to 256
  TIMSK4 |= (1 << OCIE4A);  // Enable Timer4 compare interrupt
  sei();  // Enable global interrupts
}

void loop() {
  // Check for new setpoint input from Serial Monitor
  handleSerialInput();

  // Update encoder position
  input = encoderCount;

    // Apply deadband
  if (abs(pidSetpoint - input) <= DEADBAND) {
    output = 0; // No action if within deadband
  } else {
    myPID.Compute(); // Compute PID normally outside deadband
  }

  // Drive motor based on PID output
  driveMotor(output);

  delay(10); // Loop interval
}

// Interrupt Service Routine (ISR) for Timer1
ISR(TIMER4_COMPA_vect) {
  if (currentPosition != stepperTargetPosition) {
    // Set direction
    digitalWrite(DIR_PIN, (stepperTargetPosition > currentPosition) ? LOW : HIGH);
    digitalWrite(DIR_PIN2, (stepperTargetPosition > currentPosition) ? HIGH : LOW);

    // Toggle step pin
    stepState = !stepState;
    digitalWrite(STEP_PIN, stepState);
    digitalWrite(STEP_PIN2, stepState);

    // Update current position
    if (stepState) {
      currentPosition += (stepperTargetPosition > currentPosition) ? 1 : -1;
    }
  }
}

// Interrupt Service Routine (ISR) for the encoder
void encoderISR() {
  int stateA = digitalRead(ENCODER_A);
  int stateB = digitalRead(ENCODER_B);

  if (stateA != encoderLastState) {
    if (stateA == stateB) {
      encoderCount++;
    } else {
      encoderCount--;
    }
    encoderLastState = stateA;
  }
}

// Function to drive motor
void driveMotor(double motorOutput) {
  if (motorOutput > 0) {
    analogWrite(MOTOR_PWM, motorOutput);
    digitalWrite(MOTOR_IN1, HIGH);
    digitalWrite(MOTOR_IN2, LOW);
  } else if (motorOutput < 0) {
    analogWrite(MOTOR_PWM, -motorOutput);
    digitalWrite(MOTOR_IN1, LOW);
    digitalWrite(MOTOR_IN2, HIGH);
  } else {
    digitalWrite(MOTOR_IN1, LOW);
    digitalWrite(MOTOR_IN2, LOW);
  }
}

// Interrupt Service Routine (ISR)
void limitSwitchISR() {
  currentPosition = 0;
  stepperTargetPosition = 0;
}

// Unified serial input handling for coordinate pair
void handleSerialInput() {
  if (Serial.available() > 0) {
    String inputString = Serial.readStringUntil('\n'); // Read input until newline
    inputString.trim(); // Remove extra spaces and newlines

    // Parse coordinate pair
    if (inputString.startsWith("(") && inputString.endsWith(")")) {
      int commaIndex = inputString.indexOf(',');
      if (commaIndex != -1) {
        String pidValueString = inputString.substring(1, commaIndex);
        String stepValueString = inputString.substring(commaIndex + 1, inputString.length() - 1);

        // Convert to numeric values
        pidSetpoint = pidValueString.toDouble();
        stepperTargetPosition = stepValueString.toInt();

        Serial.print("PID setpoint updated to: ");
        Serial.println(pidSetpoint);
        Serial.print("Stepper target position updated to: ");
        Serial.println(stepperTargetPosition);
      } else {
        Serial.println("Error: Invalid format. Use '(PID_value, STEP_value)'.");
      }
    } else {
      Serial.println("Error: Input must be in the format '(PID_value, STEP_value)'.");
    }
  }
}
