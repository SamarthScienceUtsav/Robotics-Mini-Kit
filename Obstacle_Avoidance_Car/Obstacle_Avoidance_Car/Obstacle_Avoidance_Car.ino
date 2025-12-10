#include <Servo.h>
#define in1 11 // Motor1 L298 Pin in1 
#define in2 10 // Motor1 L298 Pin in2 
#define in3 13 // Motor2 L298 Pin in3 
#define in4 12 // Motor2 L298 Pin in4 
#define enA 6 // Enable2 L298 Pin enA 
#define enB 7 // Enable1 L298 Pin enB 
#define trigPin 8 // Ultrasonic sensor TRIG pin
#define echoPin 9 // Ultrasonic sensor ECHO pin
#define servoPin 3 // Servo motor pin

Servo servo; // Create Servo object

void setup() {
  // Motor pins setup
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT); 
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enB, OUTPUT);
  Serial.begin(9600);

  // Ultrasonic sensor pins setup
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Initialize servo motor
  servo.attach(servoPin);
  servo.write(90); // Start at 90 degrees (center position)

  // Set initial motor speed
  analogWrite(enA, 180); // Set speed for Motor1
  analogWrite(enB, 180); // Set speed for Motor2
}

void loop() {
  int distance = scanSurroundings();
  Serial.println(distance);

  if (distance > 20) {
    forward(); // Move forward if no obstacle within 12 cm
  } else {
    Stop(); // Stop if obstacle detected
    delay(500);
    // Determine the best direction to turn
    int leftDistance = measureDistanceAtAngle(135);
    int rightDistance = measureDistanceAtAngle(45);

    if (leftDistance > rightDistance) {
      turnLeft();
      delay(500);
    } else {
      turnRight();
      delay(500);
    }
  }
}

int scanSurroundings() {
  // Scan surroundings at 90 degrees (front)
  return measureDistanceAtAngle(90);
}

int measureDistanceAtAngle(int angle) {
  servo.write(angle);
  delay(500); // Allow the servo to move to the position

  // Measure distance using ultrasonic sensor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2; // Convert to cm
  return distance;
}

void forward() {
  digitalWrite(in1, HIGH); // Right Motor forward Pin
  digitalWrite(in2, LOW);  // Right Motor backward Pin
  digitalWrite(in3, HIGH); // Left Motor forward Pin
  digitalWrite(in4, LOW);  // Left Motor backward Pin
}

void backward() {
  digitalWrite(in1, LOW);  // Right Motor backward Pin
  digitalWrite(in2, HIGH); // Right Motor forward Pin
  digitalWrite(in3, LOW);  // Left Motor backward Pin
  digitalWrite(in4, HIGH); // Left Motor forward Pin
}

void turnRight() {
  digitalWrite(in1, HIGH); // Right Motor forward Pin
  digitalWrite(in2, LOW);  // Right Motor backward Pin
  digitalWrite(in3, LOW);  // Left Motor backward Pin
  digitalWrite(in4, LOW);  // Left Motor forward Pin
}

void turnLeft() {
  digitalWrite(in1, LOW);  // Right Motor forward Pin
  digitalWrite(in2, LOW);  // Right Motor backward Pin
  digitalWrite(in3, HIGH); // Left Motor forward Pin
  digitalWrite(in4, LOW);  // Left Motor backward Pin
}

void Stop() {
  digitalWrite(in1, LOW); // Right Motor forward Pin
  digitalWrite(in2, LOW); // Right Motor backward Pin
  digitalWrite(in3, LOW); // Left Motor backward Pin
  digitalWrite(in4, LOW); // Left Motor forward Pin
}
