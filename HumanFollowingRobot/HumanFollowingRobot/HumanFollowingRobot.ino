#define in1 11  // Left motor 1st pin
#define in2 10  // Left motor 2nd pin
#define in3 13  // Right motor 1st pin
#define in4 12  // Right motor 2nd pin
#define e1 6    // Right motor enable pin
#define e2 7    // Left motor enable pin

int IR_Left = 4;   // Left IR sensor pin
int IR_Right = 5;  // Right IR sensor pin

void setup() {
  pinMode(IR_Left, INPUT);  // Set left IR sensor as input
  pinMode(IR_Right, INPUT); // Set right IR sensor as input
  pinMode(in1, OUTPUT);  // Motor control pins
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  // Set motor speed (0-255)
  analogWrite(e1, 220);  
  analogWrite(e2, 220);  
}

void loop() {
  int leftSensor = digitalRead(IR_Left);  // Read left IR sensor
  int rightSensor = digitalRead(IR_Right); // Read right IR sensor

  if (leftSensor == HIGH && rightSensor == HIGH) {
    Stop();  // Stop the robot
  } 
  else if (leftSensor == LOW && rightSensor == HIGH) {
    turnLeft();  // Turn left
  } 
  else if (leftSensor == HIGH && rightSensor == LOW) {
    turnRight();  // Turn right
  } 
  else if (leftSensor == LOW && rightSensor == LOW) {
    forward();  // Move forward
  }
}

void forward() {  // Function to move forward
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void turnLeft() {  // Function to turn left
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void turnRight() {  // Function to turn right
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

void Stop() {  // Function to stop both motors
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}
