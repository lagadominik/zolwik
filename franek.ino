int IN1=2;
int IN2=3;
int IN3=4;
int IN4=7;
int ENA=5;
int ENB=6;

int speedL = 0;
int speedR = 0;
int directionL = 0; // 0 - forward, 1 - reverse, 2 - fast stop
int directionR = 0; // 0 - forward, 1 - reverse, 2 - fast stop

int recivedSpeed = 50;
int recivedDirection = 0;

void motorDirection(int side, int direction);

void setup()
{
 pinMode(IN1,OUTPUT);
 pinMode(IN2,OUTPUT);
 pinMode(IN3,OUTPUT);
 pinMode(IN4,OUTPUT);
 pinMode(ENA,OUTPUT);
 pinMode(ENB,OUTPUT);
}

void loop()
{  
int angleDeg = recivedDirection * 360.0 / 255.0; // assuming recivedDirection is in degrees (0-255)
int strength = recivedSpeed; // assuming recivedSpeed is the joystick strength

int angleRad = (90 - angleDeg) * PI / 180.0;

int x = strength * cos(angleRad);
int y = strength * sin(angleRad);

int speed = y;

if (y > 0){
    if (x >0){
        int speedL = speed;
        motorDirection(0, 0);
        if (x < 127){
            int speedR = speed * (1 - x/strength);
            motorDirection(1, 0);
        } else {
            int speedR = speed * x/strength;
            motorDirection(1, 1);
        }

    }
    if (x <0){
        int speedR = speed;
        motorDirection(1, 0);
        if (x < 127){
            int speedL = speed * (1 - x/strength);
            motorDirection(0, 0);
        } else {
            int speedL = speed * x/strength;
            motorDirection(0, 1);
        }

    }
}
if(y < 0){
    int speed = abs(y);
    if (x >0){
        int speedL = speed;
        motorDirection(0, 1);
        if (x < 127){
            int speedR = speed * (1 - x/strength);
            motorDirection(1, 1);
        } else {
            int speedR = speed * x/strength;
            motorDirection(1, 0);
        }

    }
    if (x <0){
        int speedR = speed;
        motorDirection(1, 1);
        if (x < 127){
            int speedL = speed * (1 - x/strength);
            motorDirection(0, 1);
        } else {
            int speedL = speed * x/strength;
            motorDirection(0, 0);
        }

    }
}

 analogWrite(ENA, speedL);// motor speed  
 analogWrite(ENB, speedR);// motor speed  


}

void motorDirection(int side, int direction) {
  int pin1 = 0;
  int pin2 = 0;
    if (side == 0) { // left motor
        pin1 = IN1;
        pin2 = IN2;
    } else if (side == 1) { // right motor
        pin1 = IN3;
        pin2 = IN4;
    }

    if (direction == 0) {
        digitalWrite(pin1,HIGH);// rotate forward
        digitalWrite(pin2,LOW);
    }
    if (direction == 1) {
        digitalWrite(pin1,LOW);// rotate reverse
        digitalWrite(pin2,HIGH);
    }
    if (direction == 2) {
        digitalWrite(pin1,LOW);// fast stop
        digitalWrite(pin2,LOW);
    }
}