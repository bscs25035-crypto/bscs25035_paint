// Roll number: bscs25035

#include "picture.h"
#include "helper.h"
#include "paint_tools.h"
#include <iostream>
#include <string>
using namespace std;

Picture img;
Picture lastImg;

void showMenu() {
    cout << "      PAINT MENU      \n"
         << "DRAW:  B Brush  E Eraser  L Line\n"
         << "       R Rectangle  C Circle  T Triangle\n"
         << "       A Arc  P Polygon  X Text\n"
         << "EDIT:  M Mirror  V Flip  D Border  F Frame\n"
         << "       S Scale  W Stretch  K Crop\n"
         << "       I Tint  G Grey  J Red\n"
         << "COLOR: 1 Black 2 Red 3 Green 4 Blue 5 Yellow 6 White\n"
         << "FILE:  O Open  Q Quit\n"  ;
}

void newCanvas() {
    img.W = 800;
    img.H = 600;

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            drawPixel(img, x, y, {255, 255, 255});
            x++;
        }
        y++;
    }
}

int main() {
    newCanvas();

    Colour colours[6] = {{0, 0, 0}, {255, 0, 0}, {0, 255, 0},
                         {0, 0, 255}, {255, 255, 0}, {255, 255, 255}};
    Colour colour = colours[0];
    char tool = 'B';
    const int size = 3;
    int startX = 0, startY = 0, oldX = 0, oldY = 0;
    bool drawing = false;
    int clickX[3], clickY[3];
    int clicks = 0;

    showMenu();

    while (display(img, 60)) {
        Position pos = get_mouse_pos();
        bool inside = pos.x >= 0 && pos.x < img.W && pos.y >= 0 && pos.y < img.H;

        if (is_key_pressed('Q')) {
            close_display();
            break;
        }
        if (is_key_pressed('B')) {
            tool = 'B';
        }
        if (is_key_pressed('E')) {
            tool = 'E';
        }
        if (is_key_pressed('L')) {
            tool = 'L';
        }
        if (is_key_pressed('A')) {
            tool = 'A';
        }
        if (is_key_pressed('P')) {
            tool = 'P';
        }
        if (is_key_pressed('X')) {
            tool = 'X';
        }
        if (is_key_pressed('K')) {
            tool = 'K';
        }
        if (is_key_pressed('R')) {
            tool = 'R';
        }
        if (is_key_pressed('C')) {
            tool = 'C';
        }
        if (is_key_pressed('T')) {
            tool = 'T';
            clicks = 0;
        }

        int i = 0;
        while (i < 6) {
            if (is_key_pressed('1' + i)) {
                colour = colours[i];
            }
            i++;
        }

        if (is_key_pressed('O')) {
            if (!loadBMP(img, "input.bmp")) {
                cout << "Could not load input.bmp" << endl;
            }
        }

        if (is_key_pressed('G')) {
            grey(img);
        }
        if (is_key_pressed('J')) {
            red(img);
        }
        if (is_key_pressed('S')) {
            cout << "Type scale percent in the paint window, then Enter" << endl;
            scale(img, read_number(img));
        }
        if (is_key_pressed('W')) {
            cout << "Type width, Enter, then height, Enter in the paint window" << endl;
            int w = read_number(img);
            int h = read_number(img);
            stretch(img, w, h);
        }
        if (is_key_pressed('I')) {
            cout << "Type tint percent 0-100 in the paint window, then Enter" << endl;
            tint(img, colour, read_number(img));
        }

        if (is_key_pressed('M')) {
            mirror(img, false);
        }
        if (is_key_pressed('V')) {
            mirror(img, true);
        }
        if (is_key_pressed('D')) {
            cout << "Type border thickness in the paint window, then Enter" << endl;
            int t = read_number(img);
            border(img, t, colour);
        }
        if (is_key_pressed('F')) {
            cout << "Type frame thickness in the paint window, then Enter" << endl;
            int t = read_number(img);
            frame(img, t, colour);
        }

        if (is_mouse_left_pressed() && inside) {
            startX = oldX = pos.x;
            startY = oldY = pos.y;
            drawing = true;
            lastImg = img;

            if (tool == 'X') {
                drawing = false;
                string words;
                cout << "Type text in the paint window, then Enter" << endl;
                if (read_input(img, words, false)) {
                    text(img, pos.x, pos.y, words, 4, colour);
                }
            }

            if (tool == 'T') {
                drawing = false;
                clickX[clicks] = pos.x;
                clickY[clicks] = pos.y;
                clicks++;
                if (clicks == 3) {
                    triangle(img, clickX[0], clickY[0], clickX[1], clickY[1], clickX[2], clickY[2], colour);
                    clicks = 0;
                }
            }
        }

        if (drawing && (tool == 'B' || tool == 'E')) {
            Colour paint = colour;
            if (tool == 'E') {
                paint = {255, 255, 255};
            }
            int dy = -size;
            while (dy <= size) {
                int dx = -size;
                while (dx <= size) {
                    line(img, oldX + dx, oldY + dy, pos.x + dx, pos.y + dy, paint);
                    dx++;
                }
                dy++;
            }
            oldX = pos.x;
            oldY = pos.y;
        }

        if (drawing && tool == 'A') {
            img = lastImg;
            arc(img, startX, startY, pos.x, pos.y, colour);
        }

        if (drawing && !is_mouse_left_down()) {
            drawing = false;
            if (tool == 'L') {
                line(img, startX, startY, pos.x, pos.y, colour);
            }
            if (tool == 'R') {
                rectangle(img, startX, startY, pos.x, pos.y, colour);
            }
            if (tool == 'K') {
                crop(img, startX, startY, pos.x, pos.y);
            }
            if (tool == 'C' || tool == 'P') {
                int dx = pos.x - startX;
                int dy = pos.y - startY;
                int radius = 0;
                while ((radius + 1) * (radius + 1) <= dx * dx + dy * dy) {
                    radius++;
                }
                if (tool == 'C') {
                    circle(img, startX, startY, radius, colour);
                }
                if (tool == 'P') {
                    cout << "Type sides 3-20 in the paint window, then Enter" << endl;
                    int sides = read_number(img);
                    if (sides <= 20) {
                        shape(img, startX, startY, radius, sides, colour);
                    }
                }
            }
        }
    }

    return 0;
}

/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp paint_tools.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/