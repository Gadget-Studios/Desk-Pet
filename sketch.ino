#include <Arduino_RouterBridge.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver ServoBoard = Adafruit_PWMServoDriver(0x40); //PCA9685 Init
#define SERVOMIN  125                                                 // this is the 'minimum' pulse length count (out of 4096)
#define SERVOMAX  625                                                 // this is the 'maximum' pulse length count (out of 4096)

volatile int x;
volatile int y;
volatile int w;
volatile int h;
volatile int cx;
volatile int cy;
volatile bool new_face_pos = false; 
const int img_centerx = 320;
const int img_centery = 240;

int pet_centerx = img_centerx * 2;
int pet_centery = img_centery;
int curr_pet_xangle;
int curr_pet_yangle;

const int pat_button = 2;
int pat_button_state;
const int led1Pin = 4;
const int led2Pin = 5;

long randNum;

void update_face_pos(int nx, int ny, int nw, int nh, int ncx, int ncy) {
    x = nx;
    y = ny;
    w = nw;
    h = nh;
    cx = ncx;
    cy = ncy;
    new_face_pos = true;
}

int angleToPulse(int ang) {                             //gets the angle in degree and returns the pulse width
    ang = constrain(ang, 0, 180);                       // keep angle within servo limits
    int pulse = map(ang,0, 180, SERVOMIN,SERVOMAX);  // map angle of 0 to 180 to Servo min and Servo max 
    Serial.print("Angle: ");
    Serial.print(ang);
    Serial.print(" pulse: ");
    Serial.println(pulse);
    return pulse;
}

int calc_pet_xangle(int x) { 
    int rev_fx = x;
    rev_fx = abs(x - 640); //Reverses scale so it decreases the further the face gets from the pet, comment out if pet is on the left side
    int angle = map(rev_fx, 0, 640, 0, 90);
    return constrain(angle, 0, 90);
}

int calc_pet_yangle(int y) {
    int angle = map(y, 0, 480, 20, 160); //Added buffer to avoid pointing straight down
    return constrain(angle, 20, 160);
}

void led_action1() {
    for (i = 0; i < 5; i++) {
        digitalWrite(led1Pin, HIGH);
        digitalWrite(led2Pin, HIGH);
        millis(300);
        digitalWrite(led1Pin, LOW);
        digitalWrite(led2Pin, LOW);
        millis(300);
    }
}

void led_action2() {
    for (i = 0; i < 5; i++) {
        digitalWrite(led1Pin, HIGH);
        digitalWrite(led2Pin, LOW);
        millis(300);
        digitalWrite(led2Pin, HIGH);
        digitalWrite(led1Pin, LOW);
        millis(300);
    }
}

void setup() {
    Serial.begin(9600);
    ServoBoard.begin();
    ServoBoard.setPWMFreq(60);
    for (int i=0; i<2; i++){ //Zeroing
        ServoBoard.setPWM(i, 0, angleToPulse(90) );
    }
    curr_pet_xangle = 90;
    curr_pet_yangle = 90;
    delay(1000);
    Bridge.begin();
    Bridge.provide("update_face_pos", update_face_pos);

    pinMode(buttonPin, INPUT);
    pinMode(led1Pin, OUTPUT);
    pinMode(led2Pin, OUTPUT);

    randomSeed(analogRead(0));
}

void loop() {
    pat_button_state = digitalRead(pat_button);
    if (new_face_pos) {
        new_face_pos = false;
        int targ_x = calc_pet_xangle(cx);
        int targ_y = calc_pet_yangle(cy);
        if (curr_pet_xangle < targ_x) {
            for (int i = curr_pet_xangle; i <= targ_x; i = i + 2) {
                ServoBoard.setPWM(0, 0, angleToPulse(i));
            }
        } else if (curr_pet_xangle > targ_x) {
            for (int i = curr_pet_xangle; i >= targ_x; i = i - 2) {
                ServoBoard.setPWM(0, 0, angleToPulse(i));
            }
        }
        if (curr_pet_xangle != targ_x) {
            ServoBoard.setPWM(0, 0, angleToPulse(targ_x)); //Lands on exact target if difference is odd
        }
        if (curr_pet_yangle < targ_y) {
            for (int i = curr_pet_yangle; i <= targ_y; i = i + 2) {
                ServoBoard.setPWM(1, 0, angleToPulse(i));
            }
        } else if (curr_pet_yangle > targ_y) {
            for (int i = curr_pet_yangle; i >= targ_y; i = i - 2) {
                ServoBoard.setPWM(1, 0, angleToPulse(i));
            }
        }
        if (curr_pet_yangle != targ_y) {
            ServoBoard.setPWM(1, 0, angleToPulse(targ_y)); //Lands on exact target if difference is odd
        }
        curr_pet_xangle = targ_x;
        curr_pet_yangle = targ_y;
    }
    if (pat_button_state == HIGH) {
        randNum = random(2);
        if (randNum == 0) {
            led_action1();
        } else {
            led_action2();
        }
    }
    millis(100);
}