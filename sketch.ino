#include <Arduino_RouterBridge.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver ServoBoard = Adafruit_PWMServoDriver(0x40); //PCA9685 Init

int x;
int y;
int w;
int h;
int cx;
int cy;
bool new_face_pos = false; 
final int img_centerx = 320;
final int img_centery = 240;

int pet_centerx = img_centerx * 2;
int pet_centery = img_centery;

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
    int pulse = map(ang,0, 180, SERVOMIN,SERVOMAX);  // map angle of 0 to 180 to Servo min and Servo max 
     Serial.print("Angle: ");
     Serial.print(ang);
     Serial.print(" pulse: ");
     Serial.println(pulse);
     return pulse;
}

int calc_pet_xangle(int x) { 
    rev_fx = abs(x - 640) //Reverses scale so it increases the further the face gets from the pet, comment out if pet is on the left side
    angle = map(rev_fx, 0, 640, 0, 90);
    return angle
}

int calc_pet_yangle(int y) {
    angle = map(y, 0, 240, 20, 160) //Added buffer to avoid pointing straight down
}

