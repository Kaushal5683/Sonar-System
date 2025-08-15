#include <Servo.h>
#include <NewPing.h>

#define TRIGGER_PIN 10
#define ECHO_PIN 11
#define MAX_DISTANCE 250
#define SERVO_PIN 6

long duration;
int ditance;
Servo myServo;
Servo radarServo;
NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);

void setup() {
  pinMode(TRIGGER_PIN,OUTPUT);
  pinMode(ECHO_PIN,INPUT);
  Serial.begin(9600);
  myServo.attach(12);
  radarServo.attach(6);
}

void loop() {
  for(int i=0;i<=180;i++){  
  myServo.write(i);
  radarServo.write(i);
  delay(30);
  int distance = calculateDistance();// Calls a function for calculating the distance measured by the Ultrasonic sensor for each degree
  
  Serial.print(i); // Sends the current degree into the Serial Port
  Serial.print(","); // Sends addition character right next to the previous value needed later in the Processing IDE for indexing
  Serial.print(distance); // Sends the distance value into the Serial Port
  Serial.print("."); // Sends addition character right next to the previous value needed later in the Processing IDE for indexing
  }
  // Repeats the previous lines from 165 to 15 degrees
  for(int i=180;i>0;i--){  
  myServo.write(i);
  radarServo.write(i);
  delay(30);
  int ditance = calculateDistance();
  Serial.print(i);
  Serial.print(",");
  Serial.print(ditance);
  Serial.print(".");
  }
}
int calculateDistance(){ 
  
  digitalWrite(TRIGGER_PIN, LOW); 
  delayMicroseconds(5);
  // Sets the trigPin on HIGH state for 10 micro seconds
  digitalWrite(TRIGGER_PIN, HIGH); 
  delayMicroseconds(10);
  digitalWrite(TRIGGER_PIN, LOW);
  duration = pulseIn(ECHO_PIN, HIGH); // Reads the echoPin, returns the sound wave travel time in microseconds
  ditance= duration*0.034/2;
  return ditance;
}
