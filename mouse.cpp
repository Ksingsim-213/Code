#include <iostream>
#include "mouse.h"

int clickCount = 0;
double mouseX0, mouseY0;
double mouseX1, mouseY1;
bool lineReady = false;

// Mouse Button Callback
void mouseButtonCallback(
    GLFWwindow* window,
    int button,
    int action,
    int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT &&
        action == GLFW_PRESS)
    {
        double xpos,ypos;
       // Get Mouse Position
        glfwGetCursorPos(window, &xpos, &ypos);

        if(clickCount == 0)
        {
            mouseX0 = xpos;
            mouseY0 = ypos;
            clickCount= 1;
            lineReady = false;
        } else{
            
            mouseX1 = xpos;
            mouseY1 = ypos;
            clickCount= 0;
            lineReady = true;
        }
    }

    if (button == GLFW_MOUSE_BUTTON_RIGHT &&
        action == GLFW_PRESS)
    {
        clearLine();
    }

    if (button == GLFW_MOUSE_BUTTON_MIDDLE &&
        action == GLFW_PRESS)
    {
        std::cout << "Middle Mouse Click" << std::endl;
    }
}

void clearLine()
{
    clickCount = 0;
    mouseX0 = 0.0;
    mouseY0 = 0.0;
    mouseX1 = 0.0;
    mouseY1 = 0.0;
    lineReady = false;
}

bool getLinePoints(
    double& px0,
    double& py0,
    double& px1,
    double& py1
)
{
    if (lineReady)
    {
        px0 = mouseX0;
        py0 = mouseY0;
        px1 = mouseX1;
        py1 = mouseY1;
        return true;
    }
    return false;
}

// Initialize Mouse
void initMouse(GLFWwindow* window)
{
    glfwSetMouseButtonCallback(
        window,
        mouseButtonCallback
    );
   
}
