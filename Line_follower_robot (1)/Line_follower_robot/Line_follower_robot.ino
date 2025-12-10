//Define motor control pins for L293D motor driver
#define in1 11  // Motor1 L293D Pin in1
#define in2 10  // Motor1 L293D Pin in2
#define in3 13  // Motor2 L293D Pin in3
#define in4 12  // Motor2 L293D Pin in4
#define enA 6   // Enable pin for Motor1
#define enB 7   // Enable pin for Motor2

//Define IR sensor pins
#define R_S 3   // Right IR sensor
#define L_S 2   // Left IR sensor

void setup() {
  Serial.begin(9600); // Initialize serial communication for debugging
  
  // Set IR sensor pins as input
  pinMode(R_S, INPUT);
  pinMode(L_S, INPUT);
  
  // Set motor control pins as output
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);

  // Set initial motor speed
  analogWrite(enA, 180);  // Set speed for Motor1
  analogWrite(enB, 180);  // Set speed for Motor2

  delay(1000); // Short delay before starting loop
}

void loop() {
  int rightSensor = digitalRead(R_S); // Read right IR sensor
  int leftSensor = digitalRead(L_S);  // Read left IR sensor
  
  // Print sensor values to serial monitor for debugging
  Serial.print("Right: ");
  Serial.print(rightSensor);
  Serial.print("Left: ");
  Serial.println(leftSensor);
  
  // Determine movement based on sensor input
  if (rightSensor == 0 && leftSensor == 0) {
    forward();  // Move forward when both sensors detect white
  } else if (rightSensor == 1 && leftSensor == 0) {
    turnRight();  // Turn right when right sensor detects black
  } else if (rightSensor == 0 && leftSensor == 1) {
    turnLeft();  // Turn left when left sensor detects black
  } else if (rightSensor == 1 && leftSensor == 1) {
    Stop();  // Stop when both sensors detect black
  }
}

// Function to move forward
void forward() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH); 
  digitalWrite(in4, LOW);
}

// Function to turn right
void turnRight() {
  digitalWrite(in1, LOW); 
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH); 
  digitalWrite(in4, LOW);
}

// Function to turn left
void turnLeft() {
  digitalWrite(in1, HIGH); 
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); 
  digitalWrite(in4, LOW);
}

// Function to stop the motors
void Stop() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}
