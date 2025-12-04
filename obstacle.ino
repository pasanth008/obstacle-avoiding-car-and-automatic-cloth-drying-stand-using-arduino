#include <Servo.h>
Servo myservo;  
int pos = 0;    


const int trig = 7;  
const int echo = 4;    
int enbA=3;
int in1 = 5;       
int in2 = 6;        
int in3 = 9;        
int in4 = 10;  
int enbB=11;      
int servomotor = 8;   
 
int limit = 20;
int i;
int x = 0;
unsigned long time; 
float distance;          
float leftdistance, rightdistance;
int maxspeed=100;

void measuredistance();
void moveforward();
void turnleft();
void turnright();
void movebackward();
void stop();
void turnservoleft();
void turnservoright();
void resetservo();

void setup() {
  
  myservo.attach(servomotor); 
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);   

  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enbA, OUTPUT);
  pinMode(enbB, OUTPUT);
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  digitalWrite(enbA, LOW);
  digitalWrite(enbB, LOW);
  myservo.write(90);
  delay(500);
  Serial.begin(9600);


}

void loop()
{
  distance = 0;
  measuredistance();
  Serial.println(distance);
  if (distance > limit || distance == 0.0)
  {
      moveforward();
      Serial.println("Move Forward");
  }
  else
  {
    stop();delay(300);
    turnservoleft();
    Serial.println(leftdistance);
    turnservoright();
    Serial.println(rightdistance);
    if (rightdistance < 15.0 && leftdistance < 15.0) {
      movebackward();delay(300);stop();delay(300);
      Serial.println("Move backward");
      
    }
    else
    {
      if (rightdistance >= leftdistance)
      { movebackward();delay(300);stop();delay(300);      
        turnright();
        Serial.println("Turn right");
        delay(400);stop();delay(300);
      }
      if (rightdistance < leftdistance) 
      { movebackward();delay(300);stop();delay(300);
        turnleft();
        Serial.println("Turn left");
        delay(400);stop();delay(300);
      }
    }
  }

}
void moveforward()
{
  analogWrite(enbA, maxspeed);
  analogWrite(enbB, maxspeed);
  digitalWrite(in1, 0);
  digitalWrite(in2, 1);
  digitalWrite(in3, 0);
  digitalWrite(in4, 1);


}
void stop(){
  analogWrite(enbA, 0);
  analogWrite(enbB, 0);
  digitalWrite(in1, 0);
  digitalWrite(in2, 0);
  digitalWrite(in3, 0);
  digitalWrite(in4, 0);
  }

void turnright()
{
  analogWrite(enbA, maxspeed);
  analogWrite(enbB, 0);  
  digitalWrite(in1, 0);
  digitalWrite(in2, 1);
  digitalWrite(in3, 0);
  digitalWrite(in4, 0);


}
void turnleft()
{
  analogWrite(enbA, 0);
  analogWrite(enbB, maxspeed);
  digitalWrite(in1, 0);
  digitalWrite(in2, 0);
  digitalWrite(in3, 0);
  digitalWrite(in4, 1);

}

void movebackward()
{
  analogWrite(enbA, maxspeed);
  analogWrite(enbB, maxspeed);
  digitalWrite(in1, 1);
  digitalWrite(in2, 0);
  digitalWrite(in3, 1);
  digitalWrite(in4, 0);

}



void measuredistance()
{

  digitalWrite(trig, LOW); 
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);  
  delayMicroseconds(10); 
  digitalWrite(trig, LOW); 



  time = pulseIn(echo, HIGH, 30000);
  if (time == 0) distance = 0.0;
  else distance = time / 2.0 / 29.412;

}


void turnservoleft()
{
  myservo.write(150);             
  delay(600);
  measuredistance();
  leftdistance = distance;
  myservo.write(90);              
  delay(200);
}
void turnservoright()
{
  myservo.write(30);           
  delay(600);
  measuredistance();
  rightdistance = distance;
  myservo.write(90);              
  delay(200);
}
void resetservo()
{
  myservo.write(90);
}