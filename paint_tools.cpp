// Roll number: bscs25035

#include "paint_tools.h"
#include "helper.h"
#include <cmath>
#include <cstdio>
using namespace std;

static Picture backup;
static Picture temp;

void drawPixel(Picture& img, int x, int y, Colour c) {
    if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
        img.pic[y][x][0] = c.r;
        img.pic[y][x][1] = c.g;
        img.pic[y][x][2] = c.b;
    }
}

void line(Picture& img, int x1, int y1, int x2, int y2, Colour c) {
    int dx = x2 - x1;
    if (dx < 0) {
        dx = -dx;
    }
    int dy = y2 - y1;
    if (dy > 0) {
        dy = -dy;
    }
    int sx;
    if (x1 < x2) {
        sx = 1;
    }
    else {
        sx = -1;
    }
    int sy;
    if (y1 < y2) {
        sy = 1;
    }
    else {
        sy = -1;
    }
    int err = dx + dy;

    while (true) {
        drawPixel(img, x1, y1, c);
        if (x1 == x2 && y1 == y2) {
            break;
        }
        int e2 = 2 * err;
        if (e2 >= dy) {
            err = err + dy;
            x1 = x1 + sx;
        }
        if (e2 <= dx) {
            err = err + dx;
            y1 = y1 + sy;
        }
    }
}

void rectangle(Picture& img, int x1, int y1, int x2, int y2, Colour c) {
    line(img, x1, y1, x2, y1, c);
    line(img, x2, y1, x2, y2, c);
    line(img, x2, y2, x1, y2, c);
    line(img, x1, y2, x1, y1, c);
}

void circle(Picture& img, int cx, int cy, int radius, Colour c) {
    int x = radius;
    int y = 0;
    int err = 1 - radius;

    while (x >= y) {
        drawPixel(img, cx + x, cy + y, c);
        drawPixel(img, cx - x, cy + y, c);
        drawPixel(img, cx + x, cy - y, c);
        drawPixel(img, cx - x, cy - y, c);
        drawPixel(img, cx + y, cy + x, c);
        drawPixel(img, cx - y, cy + x, c);
        drawPixel(img, cx + y, cy - x, c);
        drawPixel(img, cx - y, cy - x, c);
        y++;
        if (err < 0) {
            err = err + 2 * y + 1;
        }
        else {
            x--;
            err = err + 2 * (y - x) + 1;
        }
    }
}

void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, Colour c) {
    line(img, x1, y1, x2, y2, c);
    line(img, x2, y2, x3, y3, c);
    line(img, x3, y3, x1, y1, c);
}

static void fillArea(Picture& img, int x1, int y1, int x2, int y2, Colour c) {
    int y = y1;
    while (y <= y2) {
        int x = x1;
        while (x <= x2) {
            drawPixel(img, x, y, c);
            x++;
        }
        y++;
    }
}

void arc(Picture& img, int x1, int y1, int x2, int y2, Colour c) {
    double halfX = (x2 - x1) / 2.0;
    double halfY = (y2 - y1) / 2.0;
    double cx = x1 + halfX;
    double cy = y1 + halfY;
    int oldX = x1;
    int oldY = y1;

    int i = 1;
    while (i <= 90) {
        double a = 3.14159265 * i / 90;
        int x = (int)lround(cx - halfX * cos(a) + halfY * sin(a));
        int y = (int)lround(cy - halfY * cos(a) - halfX * sin(a));
        line(img, oldX, oldY, x, y, c);
        oldX = x;
        oldY = y;
        i++;
    }
}

void shape(Picture& img, int cx, int cy, int radius, int sides, Colour c) {
    if (sides < 3) {
        return;
    }

    int i = 0;
    while (i < sides) {
        double a = 2 * 3.14159265 * i / sides;           // angle of this corner
        double b = 2 * 3.14159265 * (i + 1) / sides;     // angle of next corner

        int x1 = cx + (int)lround(radius * sin(a));      // this corner
        int y1 = cy - (int)lround(radius * cos(a));

        int x2 = cx + (int)lround(radius * sin(b));      // next corner
        int y2 = cy - (int)lround(radius * cos(b));

        line(img, x1, y1, x2, y2, c);                    // draw one side
        i++;
    }
}
void text(Picture& img, int x, int y, const string& words, int size, Colour c) {
    const string digits[10] = {
        "111101101101111", "010110010010111", "111001111100111", "111001111001111",
        "101101111001001", "111100111001111", "111100111101111", "111001001001001",
        "111101111101111", "111101111001111"};

    const string letters[26] = {
        "010101111101101", "110101110101110", "011100100100011", "110101101101110",  // A B C D
        "111100110100111", "111100110100100", "011100101101011", "101101111101101",  // E F G H
        "111010010010111", "001001001101010", "101101110101101", "100100100100111",  // I J K L
        "101111111101101", "110101101101101", "010101101101010", "110101110100100",  // M N O P
        "010101101111011", "110101110101101", "011100010001110", "111010010010010",  // Q R S T
        "101101101101111", "101101101101010", "101101111111101", "101101010101101",  // U V W X
        "101101010010010", "111001010100111"};                                       // Y Z

    int i = 0;
    while (i < (int)words.length()) {
        char ch = words[i];

        string shape = "000000000000000";      // blank, used for space
        if (ch >= '0' && ch <= '9') {
            shape = digits[ch - '0'];
        }
        if (ch >= 'A' && ch <= 'Z') {
            shape = letters[ch - 'A'];
        }

        int left = x + i * 4 * size;           // where this letter starts

        int k = 0;
        while (k < 15) {
            if (shape[k] == '1') {
                int col = k % 3;               // 0, 1 or 2
                int row = k / 3;               // 0 to 4
                int px = left + col * size;
                int py = y + row * size;
                fillArea(img, px, py, px + size - 1, py + size - 1, c);
            }
            k++;
        }
        i++;
    }
}

bool read_input(Picture& img, string& value, bool digitsOnly) {
    value = "";
    backup = img;

    while (display(img, 60)) {
        int key = '0';
        while (key <= '9') {
            if (is_key_pressed(key) ) {
                value = value + (char)key;
            }
            key++;
        }
        if (!digitsOnly) {
            key = 'A';
            while (key <= 'Z') {
                if (is_key_pressed(key)) {
                    value = value + (char)key;
                }
                key++;
            }
            if (is_key_pressed(32)) {
                value = value + ' ';
            }
        }
        if (value.length() > 20) {
            value.pop_back();
        }
        if (is_key_pressed(259) && !value.empty()) {
            value.pop_back();
        }

        bool done = is_key_pressed(257) || is_key_pressed(335);
        bool cancel = is_key_pressed(256);

        img = backup;
        if (done || cancel) {
            return done && !value.empty();
        }

        fillArea(img, 0, 0, img.W - 1, 16, {0, 0, 0});
        text(img, 3, 3, value, 2, {255, 255, 255});
    }
    return false;
}

int read_number(Picture& img) {
    string value;
    if (!read_input(img, value, true)) {
        return -1;
    }
    if (value.length() > 6) {
        return -1;
    }
    return stoi(value);
}

void mirror(Picture& img, bool vertical) {
    temp = img;
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            int fromX;
            if (vertical) {
                fromX = x;
            }
            else {
                fromX = img.W - 1 - x;
            }
            int fromY;
            if (vertical) {
                fromY = img.H - 1 - y;
            }
            else {
                fromY = y;
            }
            int k = 0;
            while (k < 3) {
                img.pic[y][x][k] = temp.pic[fromY][fromX][k];
                k++;
            }
            x++;
        }
        y++;
    }
}

void border(Picture& img, int thickness, Colour c) {
    if (thickness < 1) {
        return;
    }
    fillArea(img, 0, 0, img.W - 1, thickness - 1, c);
    fillArea(img, 0, img.H - thickness, img.W - 1, img.H - 1, c);
    fillArea(img, 0, 0, thickness - 1, img.H - 1, c);
    fillArea(img, img.W - thickness, 0, img.W - 1, img.H - 1, c);
}

void frame(Picture& img, int thickness, Colour c) {
    if (thickness < 1 || img.W + 2 * thickness > 1000 || img.H + 2 * thickness > 1000) {
        return;
    }

    temp = img;
    img.W = img.W + 2 * thickness;
    img.H = img.H + 2 * thickness;
    fillArea(img, 0, 0, img.W - 1, img.H - 1, c);

    int y = 0;
    while (y < temp.H) {
        int x = 0;
        while (x < temp.W) {
            Colour p = {temp.pic[y][x][0], temp.pic[y][x][1], temp.pic[y][x][2]};
            drawPixel(img, x + thickness, y + thickness, p);
            x++;
        }
        y++;
    }
}

static int readValue(const unsigned char* p) {
    return (int)(p[0] | (p[1] << 8) | (p[2] << 16) | ((unsigned int)p[3] << 24));
}

bool loadBMP(Picture& img, const char* name) {
    FILE* file = fopen(name, "rb");
    if (!file) {
        return false;
    }

    unsigned char header[54];
    if (fread(header, 1, 54, file) != 54 || header[0] != 'B' || header[1] != 'M') {
        fclose(file);
        return false;
    }

    int start = readValue(header + 10);
    int w = readValue(header + 18);
    int h = readValue(header + 22);
    bool bottomUp = h > 0;
    if (h < 0) {
        h = -h;
    }

    if (header[28] != 24 || readValue(header + 30) != 0 || w < 1 || h < 1 || w > 1000 || h > 1000) {
        fclose(file);
        return false;
    }

    fseek(file, start, SEEK_SET);
    int padding = (4 - (w * 3) % 4) % 4;
    img.W = w;
    img.H = h;

    int row = 0;
    while (row < h) {
        int y = row;
        if (bottomUp) {
            y = h - 1 - row;
        }
        int x = 0;
        while (x < w) {
            unsigned char bgr[3] = {0, 0, 0};
            fread(bgr, 1, 3, file);
            drawPixel(img, x, y, {bgr[2], bgr[1], bgr[0]});
            x++;
        }
        fseek(file, padding, SEEK_CUR);
        row++;
    }

    fclose(file);
    return true;
}

void stretch(Picture& img, int newW, int newH) {
    if (newW < 1 || newH < 1) {
        return;
    }
    if (newW > 1000) {
        newW = 1000;
    }
    if (newH > 1000) {
        newH = 1000;
    }

    temp = img;
    int y = 0;
    while (y < newH) {
        int x = 0;
        while (x < newW) {
            int oldX = x * temp.W / newW;
            int oldY = y * temp.H / newH;
            int k = 0;
            while (k < 3) {
                img.pic[y][x][k] = temp.pic[oldY][oldX][k];
                k++;
            }
            x++;
        }
        y++;
    }
    img.W = newW;
    img.H = newH;
}

void scale(Picture& img, int percent) {
    if (percent < 1 || percent > 100) {
        return;
    }
    stretch(img, img.W * percent / 100, img.H * percent / 100);
}

void tint(Picture& img, Colour c, int percent) {
    if (percent < 0 || percent > 100) {
        return;
    }
    int colour[3] = {c.r, c.g, c.b};

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            int k = 0;
            while (k < 3) {
                img.pic[y][x][k] = (img.pic[y][x][k] * (100 - percent) + colour[k] * percent) / 100;
                k++;
            }
            x++;
        }
        y++;
    }
}

void grey(Picture& img) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            unsigned char v = (img.pic[y][x][0] * 30 + img.pic[y][x][1] * 59 + img.pic[y][x][2] * 11) / 100;
            drawPixel(img, x, y, {v, v, v});
            x++;
        }
        y++;
    }
}

void red(Picture& img) {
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

void crop(Picture& img, int x1, int y1, int x2, int y2) {
    if (x1 > x2) {
        int t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y1 > y2) {
        int t = y1;
        y1 = y2;
        y2 = t;
    }
    if (x1 < 0) {
        x1 = 0;
    }
    if (y1 < 0) {
        y1 = 0;
    }
    if (x2 >= img.W) {
        x2 = img.W - 1;
    }
    if (y2 >= img.H) {
        y2 = img.H - 1;
    }
    if (x2 <= x1 || y2 <= y1) {
        return;
    }

    temp = img;
    img.W = x2 - x1 + 1;
    img.H = y2 - y1 + 1;

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            int k = 0;
            while (k < 3) {
                img.pic[y][x][k] = temp.pic[y1 + y][x1 + x][k];
                k++;
            }
            x++;
        }
        y++;
    }
}