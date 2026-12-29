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

// Servo
const int SERVO_PIN = 7; // Servo signal pin
bool hasNotDropped = 0;

// Create PID controller
PID myPID(&input, &output, &pidSetpoint, Kp, Ki, Kd, DIRECT);

void setup() {
  // Serial monitor and plotter
  Serial.begin(9600);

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
  myPID.SetSampleTime(1);         // Update interval in ms

  // Configure motor pins
  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(STEP_PIN2, OUTPUT);
  pinMode(DIR_PIN2, OUTPUT);

  pinMode(SERVO_PIN, OUTPUT); // Set servo pin as output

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

  // Servo
  delay(100);  // Wait for 1 second to make sure the servo moves to its initial position
  generatePWM(SERVO_PIN, 1000);
  delay(1000);
}

void loop() {
  // Check for new setpoint input from Serial Monitor
  handleSerialInput();
  
  //if((currentPosition != stepperTargetPosition) || (abs(pidSetpoint - input) > DEADBAND) || ){
    if(stepperTargetPosition != 0){
      hasNotDropped = 1;
    }
    // Update encoder position
    input = encoderCount;
    // Apply deadband
    if (abs(pidSetpoint - input) <= DEADBAND) {
      output = 0; // No action if within deadband
    } else {
      if (currentPosition == stepperTargetPosition){
        myPID.Compute(); // Compute PID normally outside deadband
      }
    }

    // Drive motor based on PID output
    driveMotor(output);
    //delay(10); // Loop interval
  //}
  
  if ((abs(pidSetpoint - input) <= DEADBAND) && (currentPosition == stepperTargetPosition) && (hasNotDropped==1)) {
    // Send PWM signal to control the servo
    delay(500);
    generatePWM(SERVO_PIN, 1700);
    delay(500);  // Delay before accepting another input
    generatePWM(SERVO_PIN, 1000);
    delay(500);
    hasNotDropped = 0;
    stepperTargetPosition = 0;
    pidSetpoint = 0;
  }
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

void handleSerialInput() {
  if (Serial.available() > 0) {
    String inputString = Serial.readStringUntil('\n'); // Read input until newline
    inputString.trim(); // Remove extra spaces and newlines

    // Check for "HOME" command
    if (inputString.equalsIgnoreCase("HOME")) {
      Serial.println("Received HOME command. Homing process initiated.");
      home(); // Call the home function
      return;
    }

    // Parse coordinate pair
    if (inputString.startsWith("(") && inputString.endsWith(")")) {
      int commaIndex = inputString.indexOf(',');
      if (commaIndex != -1) {
        String pidValueString = inputString.substring(1, commaIndex);
        String stepValueString = inputString.substring(commaIndex + 1, inputString.length() - 1);

        // Convert to numeric values
        pidSetpoint = pidValueString.toDouble();
        stepperTargetPosition = stepValueString.toInt();
        pidSetpoint = -pidSetpoint;
        Serial.print("PID setpoint updated to: ");
        Serial.println(pidSetpoint);
        Serial.print("Stepper target position updated to: ");
        Serial.println(stepperTargetPosition);
      } else {
        Serial.println("Error: Invalid format. Use '(PID_value, STEP_value)'.");
      }
    } else {
      Serial.println("Error: Input must be in the format '(PID_value, STEP_value)' or 'HOME'.");
    }
  }
}

// Example home function definition
void home() {
  Serial.println("Homing process started...");
  // Add the actual homing logic here (e.g., move to limit switches, reset positions, etc.)
  stepperTargetPosition = 0;
  pidSetpoint = 0;
  hasNotDropped = 0;
  Serial.println("Homing process completed.");
}

// Function to generate PWM signal with specific pulse width
void generatePWM(int pin, int pulseWidth) {
  digitalWrite(pin, HIGH);  // Start the pulse
  delayMicroseconds(pulseWidth);  // Keep the pulse high for the desired width
  digitalWrite(pin, LOW);  // End the pulse
  delayMicroseconds(20000 - pulseWidth);  // Wait for the rest of the 20ms period (50Hz frequency)
}
