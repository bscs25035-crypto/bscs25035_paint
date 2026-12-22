// Roll number: bscs25035

#include "paint_tools.h"

void drawPixel(Picture& img, int x, int y, Colour c) {
    if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
        img.pic[y][x][0] = c.r;
        img.pic[y][x][1] = c.g;
        img.pic[y][x][2] = c.b;
    }
}

void line(Picture& img, int x1, int y1, int x2, int y2, Colour c) {
    int dx = x2 - x1;
    if (dx < 0) dx = -dx;
    int dy = y2 - y1;
    if (dy > 0) dy = -dy;
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx + dy;

    while (true) {
        drawPixel(img, x1, y1, c);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x1 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y1 += sy;
        }
    }
}