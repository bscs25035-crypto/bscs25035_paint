// Roll number: bscs25035

#ifndef PAINT_TOOLS_H
#define PAINT_TOOLS_H

#include "picture.h"

struct Colour {
    unsigned char r, g, b;
};

void drawPixel(Picture& img, int x, int y, Colour c);
void line(Picture& img, int x1, int y1, int x2, int y2, Colour c);
void rectangle(Picture& img, int x1, int y1, int x2, int y2, Colour c);
void circle(Picture& img, int cx, int cy, int radius, Colour c);
void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, Colour c);

#endif