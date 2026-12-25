#include <Arduino_RouterBridge.h>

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

