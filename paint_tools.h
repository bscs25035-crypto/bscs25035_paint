// Roll number: bscs25035

#ifndef PAINT_TOOLS_H
#define PAINT_TOOLS_H

#include <string>
#include "picture.h"

struct Colour {
    unsigned char r, g, b;
};

void drawPixel(Picture& img, int x, int y, Colour c);
void line(Picture& img, int x1, int y1, int x2, int y2, Colour c);
void rectangle(Picture& img, int x1, int y1, int x2, int y2, Colour c);
void circle(Picture& img, int cx, int cy, int radius, Colour c);
void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, Colour c);
void arc(Picture& img, int x1, int y1, int x2, int y2, Colour c);
void shape(Picture& img, int cx, int cy, int radius, int sides, Colour c);
void text(Picture& img, int x, int y, const std::string& words, int size, Colour c);
bool read_input(Picture& img, std::string& value, bool digitsOnly);
int read_number(Picture& img);
void mirror(Picture& img, bool vertical);
void border(Picture& img, int thickness, Colour c);
void frame(Picture& img, int thickness, Colour c);
bool loadBMP(Picture& img, const char* name);
void stretch(Picture& img, int newW, int newH);
void scale(Picture& img, int percent);
void crop(Picture& img, int x1, int y1, int x2, int y2);
void tint(Picture& img, Colour c, int percent);
void grey(Picture& img);
void red(Picture& img);

#endif