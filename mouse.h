#ifndef MOUSE_H
#define MOUSE_H

#include <GLFW/glfw3.h>

// Register Mouse Events
void initMouse(GLFWwindow* window);

// Mouse Button Event
void mouseButtonCallback(
    GLFWwindow* window,
    int button,
    int action,
    int mods
);
// Get Line Coordinates
bool getLinePoints(
    double& x0,
    double& y0,
    double& x1,
    double& y1
);

// Clear the currently selected line
void clearLine();

#endif