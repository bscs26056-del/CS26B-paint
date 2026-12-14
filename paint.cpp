// Roll number: bscs26056
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

// The window displays img. The first pixel is img.pic[0][0].
Picture img;

void pixel(int x, int y, int r, int g, int b) {
    if (x < 0 || x >= img.W || y < 0 || y >= img.H) return;
    img.pic[y][x][0] = r;
    img.pic[y][x][1] = g;
    img.pic[y][x][2] = b;
}

void blank() {
    img.W = 600;
    img.H = 400;
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            pixel(x, y, 255, 255, 255);
            x++;
        }
        y++;
    }
}

// A small black square makes the pen easy to see.
void pen(int x, int y) {
    int row = y - 1;
    while (row <= y + 1) {
        int col = x - 1;
        while (col <= x + 1) {
            pixel(col, row, 0, 0, 0);
            col++;
        }
        row++;
    }
}

void input() {
    if (is_key_pressed('Q')) {
        close_display();
        return;
    }
    if (is_key_pressed('N')) blank();
    Position p = get_mouse_pos();
    if (p.x < 0 || p.y < 0 || p.x >= img.W || p.y >= img.H) return;
    if (is_mouse_left_down()) pen(p.x, p.y);
}

int main() {
    blank();
    cout << "Hold left mouse to draw. N = new, Q = quit." << endl;
    while (display(img, 60)) {
        input();
    }
    return 0;
}
