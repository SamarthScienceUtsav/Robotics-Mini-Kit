#define in1 11  // Left motor 1st pin
#define in2 10  // Left motor 2nd pin
#define in3 13  // Right motor 1st pin
#define in4 12  // Right motor 2nd pin
#define e1 6   // Right motor enable pin
#define e2 7   // Left motor enable pin

int LDR_Left = 4;   // LDR sensor on the left
int LDR_Right = 5;  // LDR sensor on the right

void setup() {
  pinMode(LDR_Left, INPUT);  // Set left LDR as input
  pinMode(LDR_Right, INPUT); // Set right LDR as input
  pinMode(in1, OUTPUT);  // Motor control pins
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  // Set motor speed (0-255)
  analogWrite(e1, 220);  
  analogWrite(e2, 220);  
}

void loop() {
  // Read LDR sensor values (HIGH or LOW)
  int LDR_Left_Value = digitalRead(LDR_Left);
  int LDR_Right_Value = digitalRead(LDR_Right);

  if (LDR_Left_Value == HIGH && LDR_Right_Value == HIGH) {
    Stop();  // Stop both motors
  }

  if (LDR_Left_Value == LOW && LDR_Right_Value == HIGH) {
    turnLeft();  // Turn left
  }

  if (LDR_Left_Value == HIGH && LDR_Right_Value == LOW) {
    turnRight();  // Turn right
  }

  if (LDR_Left_Value == LOW && LDR_Right_Value == LOW) {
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
