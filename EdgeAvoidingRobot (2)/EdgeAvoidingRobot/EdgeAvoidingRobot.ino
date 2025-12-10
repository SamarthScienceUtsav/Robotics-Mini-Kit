#define in1 11  // Left motor 1st pin
#define in2 10  // Left motor 2nd pin
#define in3 13  // Right motor 1st pin
#define in4 12  // Right motor 2nd pin
#define Sensor 2  // Sensor input pin
#define enB 6  // Enable pin for Motor2 (controls speed)
#define enA 7  // Enable pin for Motor1 (controls speed)

void setup(){ 
  pinMode(Sensor, INPUT);  // Set sensor pin as input
  pinMode(in1, OUTPUT);  // Set motor control pins as output
  pinMode(in2, OUTPUT); 
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT); 
  Serial.begin(9600);  // Start serial communication

  analogWrite(enA, 180);  // Set motor1 speed (0-255)
  analogWrite(enB, 180);  // Set motor2 speed (0-255)
}

void loop(){
  int Sensorin = digitalRead(Sensor);  // Read sensor value
  Serial.println(Sensorin);  // Print sensor value to serial monitor
  delay(100);

  if (Sensorin == LOW) {  // If no obstacle detected
    forward();  // Move forward
  }
  else {  // If obstacle detected
    Stop();  // Stop the motors
    delay(300);

    backward();  // Move backward
    delay(1000);

    Stop();  // Stop the motors
    delay(300);

    turnRight();  // Turn right
    delay(500);
  }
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

void Stop() {  // Function to stop the motors
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}
