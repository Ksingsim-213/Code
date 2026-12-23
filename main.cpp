#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "mouse.h"
#include "bresenhamLine.h"
int main()
{
    // Initialize GLFW
    if (!glfwInit())
    {
        std::cout << "GLFW Error" << std::endl;
        return -1;
    }

    // OpenGL Version 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    glfwWindowHint(
        GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE
    );

    // Create Window
    GLFWwindow* window = glfwCreateWindow(
        2000, 800,
        "DDA Line Algorithm",
        nullptr, nullptr
    );

    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // Initialize GLAD
    if (!gladLoadGLLoader(
        (GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "GLAD Error" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // Set Viewport
    glViewport(0, 0, 2000, 800);

    // Initialize Mouse
    initMouse(window);

    // Initialize DDA
    // if (!initDDALine())
    // {
    //     std::cout << "DDA Initialization Error" << std::endl;
    //     glfwDestroyWindow(window);
    //     glfwTerminate();
    //     return -1;
    // }

    if (!initBresenhamLine())
    {
    std::cout << "Bresenham Initialization Error"
              << std::endl;

    glfwDestroyWindow(window);
    glfwTerminate();
    return -1;
    }


    // Background Color
    glClearColor(0.0f, 0.0f, 0.1f, 1.0f);

    // Main Loop
    while (!glfwWindowShouldClose(window))
    {
        // Process Mouse Events
        glfwPollEvents();

       // glClear(GL_COLOR_BUFFER_BIT);

        double x0, y0, x1, y1;

        // Get Mouse Coordinates
        if (getLinePoints(x0, y0, x1, y1))
        {
            // Draw DDA Line
            // drawDDALine(
            //     (float)x0,
            //     (float)y0,
            //     (float)x1,
            //     (float)y1,
            //     2000,
            //     800
            // );
            // Draw Bresenham
            drawBresenhamLine(
                x0, y0,
                x1, y1,
                2000, 800
        );
        void cleanupBresenhamLine();
           
        }

        glfwSwapBuffers(window);

    }



    // Cleanup
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}