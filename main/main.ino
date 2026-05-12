// # include <SoftwareSerial.h>
# define enableA 5  // PWM
# define enableB 6  // PWM
# define IN1 2
# define IN2 3
# define IN3 4
# define IN4 7
#include <SoftwareSerial.h>
SoftwareSerial BTserial(10, 11); // RX | TX
 
const long baudRate = 9600; 
boolean NL = true;
void setup()
{
   Serial.begin(9600);
    Serial.println(" ");
 
    BTserial.begin(baudRate);
    Serial.print("BTserial started at "); Serial.println(baudRate);
    Serial.println(" ");
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
}

char c = "";
int speedA = 0; // lewo
int speedB = 0; // prawo
int A = 0;
int B = 0;

void  loop(){
   if (BTserial.available())
    {
        c = BTserial.read();
        Serial.println(c);
    }
    switch(c){
      case 'f':
        speedA = 255;
        speedB = 255;
        break;
      case 'r':
        speedA = -255;
        speedB = 255;
        break;
      case 'l':
        speedA = 255;
        speedB = -255;
        break;
      case 'b':
        speedA = -255;
        speedB = -255;
        break;
      case 's':
        A = 0;
        speedA = 0;
        B = 0;
        speedB = 0;
      break;
    }



  if (speedA < 0){  // tył
    A = abs(speedA);
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  }else if(speedA > 0){  // przód
    A = speedA;
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  }

  if (speedB < 0){  // tył
    B = abs(speedB);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  }else if(speedB > 0){  // przód
    B = speedB;
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  }

  analogWrite(enableA, A);
  analogWrite(enableB, B);
}

void stopRobot(){
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}