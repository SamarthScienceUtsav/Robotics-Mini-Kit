#define in1 11  // Motor1 L298 Pin in1
#define in2 10  // Motor1 L298 Pin in2
#define in3 13  // Motor2 L298 Pin in3
#define in4 12  // Motor2 L298 Pin in4
#define enA 6   // Enable1 L298 Pin enA (controls speed of Motor1)
#define enB 7   // Enable2 L298 Pin enB (controls speed of Motor2)

void setup() {
  // Set motor control pins as outputs
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enA, OUTPUT);  
  pinMode(enB, OUTPUT);

  // Set motor speeds (PWM 0-255)
  analogWrite(enA, 220);  
  analogWrite(enB, 220);  
}

void loop() {
  delay(5000);  // Wait 5 seconds before starting

  for (int i = 0; i < 2; i++) {  // Repeat 2 times
    for (int i = 0; i < 4; i++) {  // Move in a square (4 sides)
      forward();  // Move forward
      delay(2000);  // Move forward for 2 seconds
      turnRight();  // Turn right
      delay(800);  // Turn for 0.8 seconds
    }
  }
  Stop();  // Stop after completing movement
}

void forward() {  // Function to move forward
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);   
  digitalWrite(in3, HIGH);  
  digitalWrite(in4, LOW);   
}

void backward() {  // Function to move backward
  digitalWrite(in1, LOW); 
  digitalWrite(in2, HIGH); 
  digitalWrite(in3, LOW); 
  digitalWrite(in4, HIGH); 
}

void turnRight() {  // Function to turn right
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW); 
  digitalWrite(in3, LOW); 
  digitalWrite(in4, LOW); 
}

void turnLeft() {  // Function to turn left
  digitalWrite(in1, LOW); 
  digitalWrite(in2, LOW);  
  digitalWrite(in3, HIGH); 
  digitalWrite(in4, LOW); 
}

void Stop() {  // Function to stop the motors
  digitalWrite(in1, LOW); 
  digitalWrite(in2, LOW);  
  digitalWrite(in3, LOW); 
  digitalWrite(in4, LOW);  
}
