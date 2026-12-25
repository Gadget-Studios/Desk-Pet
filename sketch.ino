#include <Arduino_RouterBridge.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver ServoBoard = Adafruit_PWMServoDriver(0x40); //PCA9685 Init
#define SERVOMIN  125                                                 // this is the 'minimum' pulse length count (out of 4096)
#define SERVOMAX  625                                                 // this is the 'maximum' pulse length count (out of 4096)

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
int curr_pet_xangle;
int curr_pet_yangle;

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

void setup {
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
    Bridge.provide("update_face", update_face);
}

void loop {
    if (new_face_pos) {
        new_face_pos = false;
        targ_x = calc_pet_xangle(cx);
        targ_y = calc_pet_yangle(cy);
        if (curr_pet_xangle < targ_x) {
            for (int i = curr_pet_xangle; i <= targ_x; i = i + 2) {
                ServoBoard.setPWM(0, 0, angleToPulse(i));
            }
        } else if (curr_pet_xangle > targ_x) {
            for (int i = curr_pet_xangle; i >= targ_x; i = i - 2) {
                ServoBoard.setPWM(0, 0, angleToPulse(i));
            }
        }
        if (curr_pet_yangle < targ_y) {
            for (int i = curr_pet_yangle; i <= targ_y; i = i + 2) {
                ServoBoard.setPWM(0, 0, angleToPulse(i));
            }
        } else if (curr_pet_yangle > targ_y) {
            for (int i = curr_pet_yangle; i >= targ_y; i = i - 2) {
                ServoBoard.setPWM(0, 0, angleToPulse(i));
            }
        }
        curr_pet_xangle = targ_x;
        curr_pet_yangle = targ_y;
    }
    delay(500);
}