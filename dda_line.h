#ifndef DDA_LINE_H
#define DDA_LINE_H
bool initDDALine();
void drawDDALine(
    float x0,
    float y0,
    float x1,
    float y1,
    int width,
    int height
);
void cleanupDDALine();
#endif