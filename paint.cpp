// Roll number: bscs26056
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
using namespace std;

// The window displays img. The first pixel is img.pic[0][0].
Picture img;
Picture temp;
char tool = 'P';
bool firstClick = true;
int startX, startY;
bool typing = false;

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

// Take one step per pixel along the longer side.
void line(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = abs(dx);
    if (abs(dy) > steps) steps = abs(dy);
    if (steps == 0) steps = 1;
    int i = 0;
    while (i <= steps) {
        int x = x1 + dx * i / steps;
        int y = y1 + dy * i / steps;
        pixel(x, y, 0, 0, 0);
        i++;
    }
}

void rectangle(int x1, int y1, int x2, int y2) {
    line(x1, y1, x2, y1);
    line(x2, y1, x2, y2);
    line(x2, y2, x1, y2);
    line(x1, y2, x1, y1);
}

void triangle(int x1, int y1, int x2, int y2) {
    int middle = (x1 + x2) / 2;
    line(middle, y1, x1, y2);
    line(x1, y2, x2, y2);
    line(x2, y2, middle, y1);
}

// Join the middle points of four sides to make a diamond.
void shape(int x1, int y1, int x2, int y2) {
    int midX = (x1 + x2) / 2;
    int midY = (y1 + y2) / 2;
    line(midX, y1, x2, midY);
    line(x2, midY, midX, y2);
    line(midX, y2, x1, midY);
    line(x1, midY, midX, y1);
}

// The horizontal gap between clicks is the radius.
// A one-pixel ring lies between radius r and radius r + 1.
void arc(int cx, int cy, int r, bool upper) {
    int y = 0;
    while (y <= r) {
        int x = -r;
        while (x <= r) {
            int square = x * x + y * y;
            if (square >= r * r && square < (r + 1) * (r + 1)) {
                if (upper) pixel(cx + x, cy - y, 0, 0, 0);
                else pixel(cx + x, cy + y, 0, 0, 0);
            }
            x++;
        }
        y++;
    }
}

void circle(int cx, int cy, int r) {
    arc(cx, cy, r, true);
    arc(cx, cy, r, false);
}

// Five rows of three cells per character. A 1 means black.
const char keys[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
const char letters[36][16] = {
    "010101111101101", "110101110101110",  // A B
    "011100100100011", "110101101101110",  // C D
    "111100110100111", "111100110100100",  // E F
    "011100101101011", "101101111101101",  // G H
    "111010010010111", "001001001101010",  // I J
    "101101110101101", "100100100100111",  // K L
    "101111111101101", "101111111111101",  // M N
    "010101101101010", "110101110100100",  // O P
    "010101101111011", "110101110101101",  // Q R
    "011100010001110", "111010010010010",  // S T
    "101101101101111", "101101101101010",  // U V
    "101101111111101", "101101010101101",  // W X
    "101101010010010", "111001010100111",  // Y Z
    "111101101101111", "010110010010111",  // 0 1
    "111001111100111", "111001111001111",  // 2 3
    "101101111001001", "111100111001111",  // 4 5
    "111100111101111", "111001010010010",  // 6 7
    "111101111101111", "111101111001111",  // 8 9
};

void text(int x, int y, int index) {
    int row = 0;
    while (row < 5) {
        int col = 0;
        while (col < 3) {
            if (letters[index][row * 3 + col] == '1')
                pen(x + col * 3, y + row * 3);
            col++;
        }
        row++;
    }
}

void typeLetter() {
    if (is_key_pressed(257) || is_key_pressed(256)) {
        typing = false;
        tool = 'P';
        return;
    }
    if (is_key_pressed(32)) startX += 12;
    int i = 0;
    while (i < 36) {
        if (is_key_pressed(keys[i])) {
            text(startX, startY, i);
            startX += 12;
        }
        i++;
    }
}

void click(int x, int y) {
    if (firstClick) {
        startX = x;
        startY = y;
        if (tool == 'T') typing = true;
        else firstClick = false;
        return;
    }
    int radius = abs(x - startX);
    if (tool == 'L') line(startX, startY, x, y);
    if (tool == 'R') rectangle(startX, startY, x, y);
    if (tool == 'J') triangle(startX, startY, x, y);
    if (tool == 'H') shape(startX, startY, x, y);
    if (tool == 'C') circle(startX, startY, radius);
    if (tool == 'A') arc(startX, startY, radius, true);
    firstClick = true;
}

void input() {
    if (typing) {
        typeLetter();
        return;
    }
    if (is_key_pressed(256)) {
        tool = 'P';
        firstClick = true;
        return;
    }
    if (is_key_pressed('Q')) {
        close_display();
        return;
    }
    int key = 'A';
    while (key <= 'Z') {
        if (is_key_pressed(key)) {
            firstClick = true;
            tool = 'P';
            if (key == 'L' || key == 'R' || key == 'J' || key == 'H' ||
                key == 'C' || key == 'A' || key == 'T') tool = key;
        }
        key++;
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
    if (tool == 'P' && is_mouse_left_down()) pen(p.x, p.y);
    if (tool != 'P' && is_mouse_left_pressed()) click(p.x, p.y);
}

int main() {
    blank();
    cout << "Hold left mouse to draw. N = new, Q = quit." << endl;
    cout << "O = input.bmp, G = grey, D = red, I = blue tint." << endl;
    cout << "Two clicks: L line, R box, J triangle, H diamond, C circle, A arc." << endl;
    cout << "T then click and type. Enter ends text. P = pen." << endl;
    while (display(img, 60)) {
        input();
    }
    return 0;
}
