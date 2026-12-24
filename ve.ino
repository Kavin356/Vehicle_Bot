// Define motor driver pins
#define ENA 4  // Enable pin for Motor A (PWM)
#define IN1 6  // Motor A direction pin 1
#define IN2 7  // Motor A direction pin 2
#define IN3 8  // Motor B direction pin 1
#define IN4 9  // Motor B direction pin 2
#define ENB 10 // Enable pin for Motor B (PWM)

void setup() {
    // Set motor control pins as outputs
    pinMode(ENA, OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);
    pinMode(ENB, OUTPUT);

    // Set initial motor speed
    analogWrite(ENA, 100);  // Speed control (0-255)
    analogWrite(ENB, 100);
}

void loop() {
    // Move forward
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    delay(2000);  // Move forward for 2 seconds

    // Stop motors
    stopMotors();
    delay(1000);  // Stop for 1 second

    // Move backward
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    delay(2000);  // Move backward for 2 seconds

    // Stop again
    stopMotors();
    delay(1000);  // Stop for 1 second
}

// Function to stop motors
void stopMotors() {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
}

