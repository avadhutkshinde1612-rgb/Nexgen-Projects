#include <ESP32Servo.h>

#define TRIG_PIN    32
#define ECHO_PIN    35
#define SERVO_PIN   33
#define BUZZER_PIN 2
#define MOTOR1_PIN  18
#define MOTOR2_PIN  19
#define MOTOR3_PIN  17
#define MOTOR4_PIN  5

#define DISTANCE_THRESHOLD 20  // in cm
#define SERVO_RIGHT        0
#define SERVO_LEFT         180
#define SERVO_CENTER       90

Servo myServo;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(MOTOR1_PIN, OUTPUT);
  pinMode(MOTOR2_PIN, OUTPUT);
  pinMode(MOTOR3_PIN, OUTPUT);
  pinMode(MOTOR4_PIN, OUTPUT);
  myServo.attach(SERVO_PIN);
  myServo.write(SERVO_CENTER); // Center forward
}

float measureDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  float distance = duration * 0.034 / 2;
  return distance;
}

void motorForward() {
  Serial.println("Forward");
  digitalWrite(MOTOR1_PIN, HIGH);
  digitalWrite(MOTOR2_PIN, LOW);
  digitalWrite(MOTOR3_PIN, HIGH);
  digitalWrite(MOTOR4_PIN, LOW);
}

void motorStop() {
  Serial.println("Stop");
  digitalWrite(MOTOR1_PIN, LOW);
  digitalWrite(MOTOR2_PIN, LOW);
  digitalWrite(MOTOR3_PIN, LOW);
  digitalWrite(MOTOR4_PIN, LOW);
}

void motorLeft() {
  Serial.println("Left");
  digitalWrite(MOTOR1_PIN, LOW);
  digitalWrite(MOTOR2_PIN, HIGH);
  digitalWrite(MOTOR3_PIN, HIGH);
  digitalWrite(MOTOR4_PIN, LOW);
}

void motorRight() {
  Serial.println("Right");
  digitalWrite(MOTOR1_PIN, HIGH);
  digitalWrite(MOTOR2_PIN, LOW);
  digitalWrite(MOTOR3_PIN, LOW);
  digitalWrite(MOTOR4_PIN, HIGH);
}

void loop() {
  myServo.write(SERVO_CENTER);
  delay(400); // Wait for servo to settle

  float centerDist = measureDistance();
  Serial.print("Center Distance: ");
  Serial.println(centerDist);

  if (centerDist < DISTANCE_THRESHOLD && centerDist > 0) {
    // Object detected ahead - scan sides
    motorStop();
    digitalWrite(BUZZER_PIN, HIGH);

    // Check right
    myServo.write(SERVO_RIGHT);
    delay(500);
    float rightDist = measureDistance();
    Serial.print("Right Distance: ");
    Serial.println(rightDist);

    // Check left
    myServo.write(SERVO_LEFT);
    delay(500);
    float leftDist = measureDistance();
    Serial.print("Left Distance: ");
    Serial.println(leftDist);

    // Return to center
    myServo.write(SERVO_CENTER);
    delay(300);

    digitalWrite(BUZZER_PIN, LOW);

    // Decide direction
    if (leftDist > rightDist) {
      motorLeft();
      delay(600);
    } else {
      motorRight();
      delay(600);
    }
    motorForward();
  } else {
    // Path clear ahead
    digitalWrite(BUZZER_PIN, LOW);
    motorForward();
  }
  delay(300);
}