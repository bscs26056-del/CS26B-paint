// Roll number: bscs26056
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <fstream>
using namespace std;

// The window displays img. The first pixel is img.pic[0][0].
Picture img;
Picture temp;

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

// BMP stores the least significant byte first.
// Two bytes 1 and 2 mean 1 + 2 * 256.
long long readBytes(ifstream& file, int count) {
    long long value = 0;
    long long place = 1;
    while (count > 0) {
        int byteValue = file.get();
        if (byteValue < 0) return -1;
        value = value + byteValue * place;
        place = place * 256;
        count--;
    }
    return value;
}

bool openBMP() {
    ifstream file("input.bmp", ios::binary);
    if (!file || file.get() != 'B' || file.get() != 'M') return false;
    file.seekg(10);
    long long offset = readBytes(file, 4);
    long long header = readBytes(file, 4);
    long long w = readBytes(file, 4);
    long long h = readBytes(file, 4);
    if (header < 40 || offset < 14 + header) return false;
    if (readBytes(file, 2) != 1) return false;   // one plane
    if (readBytes(file, 2) != 24) return false;  // 24 bits per pixel
    if (readBytes(file, 4) != 0) return false;   // no compression

    // A negative height in the file means the first row is the top row.
    bool topFirst = h >= 2147483648LL;
    if (topFirst) h = 4294967296LL - h;
    if (w < 1 || w > 1000 || h < 1 || h > 1000) return false;
    temp.W = w;
    temp.H = h;
    file.seekg(offset);
    int padding = (4 - (3 * temp.W) % 4) % 4;
    int row = 0;
    while (row < temp.H) {
        int y = temp.H - 1 - row;
        if (topFirst) y = row;
        int x = 0;
        while (x < temp.W) {
            temp.pic[y][x][2] = file.get();  // blue
            temp.pic[y][x][1] = file.get();  // green
            temp.pic[y][x][0] = file.get();  // red
            x++;
        }
        file.ignore(padding);
        if (!file || file.gcount() != padding) return false;
        row++;
    }
    img = temp;
    return true;
}

// Visit every pixel once. Each command changes its own channels.
void grey() {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            int sum = img.pic[y][x][0] + img.pic[y][x][1] + img.pic[y][x][2];
            int average = sum / 3;
            pixel(x, y, average, average, average);
            x++;
        }
        y++;
    }
}

void red() {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][1] = 0;
            img.pic[y][x][2] = 0;
            x++;
        }
        y++;
    }
}

void tint() {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            int blue = img.pic[y][x][2];
            img.pic[y][x][2] = (blue + 255) / 2;
            x++;
        }
        y++;
    }
}

void input() {
    if (is_key_pressed('Q')) {
        close_display();
        return;
    }
    if (is_key_pressed('N')) blank();
    if (is_key_pressed('O')) {
        if (!openBMP()) cout << "Cannot read input.bmp" << endl;
    }
    if (is_key_pressed('G')) grey();
    if (is_key_pressed('D')) red();
    if (is_key_pressed('I')) tint();
    Position p = get_mouse_pos();
    if (p.x < 0 || p.y < 0 || p.x >= img.W || p.y >= img.H) return;
    if (is_mouse_left_down()) pen(p.x, p.y);
}

int main() {
    blank();
    cout << "Hold left mouse to draw. N = new, Q = quit." << endl;
    cout << "O = input.bmp, G = grey, D = red, I = blue tint." << endl;
    while (display(img, 60)) {
        input();
    }
    return 0;
}
