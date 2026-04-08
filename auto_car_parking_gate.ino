
#include<Servo.h>
Servo s1;
const int trigPin = 7;
const int echoPin = 6;
const int greenLedPin = 8;
const int redLedPin = 12;
long duration;
int distanceCm, distanceInch, p, pos = 0;

void setup()
{

  Serial.begin(9600); 
    s1.attach(5);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(greenLedPin,OUTPUT);
  pinMode(redLedPin,OUTPUT);
}
void loop() 
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distanceCm= duration*0.034/2;
  distanceInch = duration*0.0133/2;

  Serial.println("Distance cm: ");
  Serial.println(distanceCm);
  delay(500);

  if(distanceCm <15)
  {
      if (pos == 0) {
        for(p=0; p<=90; p+=1) {
          s1.write(p);
          delay(15);
        }
        pos = 90;
    }
    digitalWrite(greenLedPin,HIGH);
    digitalWrite(redLedPin,LOW); 
    delay(1000);
  }

  else
  { 
    if (pos >= 90) {
        for(p=90; p>=0; p-=1) {
          s1.write(p);
          delay(15);
        }
        pos = 0;
    }
      digitalWrite(greenLedPin,LOW);
      digitalWrite(redLedPin,HIGH);     
    delay(1000);

  }
}


