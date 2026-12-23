#ifndef BRESENHAM_LINE_H
#define BRESENHAM_LINE_H

#include <glad/glad.h>

bool initBresenhamLine();

void drawBresenhamLine(
    float x0,
    float y0,
    float x1,
    float y1,
    int width,
    int height
);

void cleanupBresenhamLine();

#endif