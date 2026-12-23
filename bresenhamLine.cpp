#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

#include <glad/glad.h>
#include "bresenhamLine.h"

// OpenGL Objects
GLuint bresenhamShaderProgram = 0;
GLuint bresenhamVAO = 0;
GLuint bresenhamVBO = 0;

// Vertex Shader
const char* bresenhamVertexShaderSource = R"(
#version 330 core

layout (location = 0) in vec2 aPos;

void main()
{
    gl_Position = vec4(aPos, 0.0, 1.0);
}
)";

// Fragment Shader
const char* bresenhamFragmentShaderSource = R"(
#version 330 core

out vec4 FragColor;

void main()
{
    FragColor = vec4(1.0, 0.7, 1.0, 1.0);
}
)";

// Compile Shader
GLuint compileBresenhamShader(
    GLenum type,
    const char* source)
{
    GLuint shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char infoLog[512];

        glGetShaderInfoLog(
            shader, 512, nullptr, infoLog
        );

        std::cout << "Shader Error:\n"
                  << infoLog << std::endl;

        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

// Initialize Bresenham
bool initBresenhamLine()
{
    // Compile Vertex Shader
    GLuint vertexShader = compileBresenhamShader(
        GL_VERTEX_SHADER,
        bresenhamVertexShaderSource
    );

    if (vertexShader == 0)
        return false;

    // Compile Fragment Shader
    GLuint fragmentShader = compileBresenhamShader(
        GL_FRAGMENT_SHADER,
        bresenhamFragmentShaderSource
    );

    if (fragmentShader == 0)
    {
        glDeleteShader(vertexShader);
        return false;
    }

    // Create Shader Program
    bresenhamShaderProgram = glCreateProgram();

    glAttachShader(bresenhamShaderProgram, vertexShader);
    glAttachShader(bresenhamShaderProgram, fragmentShader);

    glLinkProgram(bresenhamShaderProgram);

    GLint success;

    glGetProgramiv(
        bresenhamShaderProgram,
        GL_LINK_STATUS,
        &success
    );

    if (!success)
    {
        char infoLog[512];

        glGetProgramInfoLog(
            bresenhamShaderProgram,
            512,
            nullptr,
            infoLog
        );

        std::cout << "Link Error:\n"
                  << infoLog << std::endl;

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        glDeleteProgram(bresenhamShaderProgram);

        bresenhamShaderProgram = 0;

        return false;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // Create VAO and VBO
    glGenVertexArrays(1, &bresenhamVAO);
    glGenBuffers(1, &bresenhamVBO);

    glBindVertexArray(bresenhamVAO);

    glBindBuffer(GL_ARRAY_BUFFER, bresenhamVBO);

    glVertexAttribPointer(
        0,
        2,
        GL_FLOAT,
        GL_FALSE,
        2 * sizeof(float),
        (void*)0
    );

    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    std::cout << "Bresenham Initialized Successfully"
              << std::endl;

    return true;
}

void drawBresenhamLine(
    float x0,
    float y0,
    float x1,
    float y1,
    int width,
    int height)
{

    // convert
    int xStart = static_cast<int>(std::round(x0));
    int yStart = static_cast<int>(std::round(y0));

    int xEnd = static_cast<int>(std::round(x1));
    int yEnd = static_cast<int>(std::round(y1));

    int dx = std::abs(xEnd - xStart);
    int dy = std::abs(yEnd - yStart);

    int x = xStart;
    int y = yStart;
    std::vector<float> vertices;

    
    if (dx >= dy)
    {
        int p = 2 * dy - dx;
        if (xStart <= xEnd)
        {
            while (x <= xEnd)
            {
                float ndcX = (2.0f * (x + 0.5f) / width) - 1.0f;
                float ndcY = 1.0f - (2.0f * (y + 0.5f) / height);

                vertices.push_back(ndcX);
                vertices.push_back(ndcY);

                x++; // ตัวนี้แหละครับที่หายไป ทำให้ลูปค้าง
                if (p < 0)
                {
                    p = p + 2 * dy;
                }
                else
                {
                    if (yStart < yEnd) y++;
                    else y--;
                    p = p + 2 * dy - 2 * dx;
                }
            }
        }
        else
        {
            while (x >= xEnd)
            {
                float ndcX = (2.0f * (x + 0.5f) / width) - 1.0f;
                float ndcY = 1.0f - (2.0f * (y + 0.5f) / height);

                vertices.push_back(ndcX);
                vertices.push_back(ndcY);

                x--; // ตัวนี้ด้วยครับ
                if (p < 0)
                {
                    p = p + 2 * dy;
                }
                else
                {
                    if (yStart < yEnd) y++;
                    else y--;
                    p = p + 2 * dy - 2 * dx;
                }
            }
        }
    }
    else
    {
        int p = 2 * dx - dy; // สลับ dx กับ dy

        if (yStart <= yEnd) // ลากลงล่าง
        {
            while (y <= yEnd)
            {
                float ndcX = (2.0f * (x + 0.5f) / width) - 1.0f;
                float ndcY = 1.0f - (2.0f * (y + 0.5f) / height);

                vertices.push_back(ndcX);
                vertices.push_back(ndcY);

                y++; // y เดินนำแทน
                if (p < 0)
                {
                    p = p + 2 * dx; // สลับเป็น dx
                }
                else
                {
                    if (xStart < xEnd) x++;
                    else x--;
                    p = p + 2 * dx - 2 * dy; // สลับ dx กับ dy
                }
            }
        }
        else // ลากขึ้นบน (yStart > yEnd)
        {
            while (y >= yEnd)
            {
                float ndcX = (2.0f * (x + 0.5f) / width) - 1.0f;
                float ndcY = 1.0f - (2.0f * (y + 0.5f) / height);

                vertices.push_back(ndcX);
                vertices.push_back(ndcY);

                y--; // y เดินนำถอยขึ้นบน
                if (p < 0)
                {
                    p = p + 2 * dx;
                }
                else
                {
                    if (xStart < xEnd) x++;
                    else x--;
                    p = p + 2 * dx - 2 * dy;
                }
            }
        }
    }

    //send
    glUseProgram(bresenhamShaderProgram);
    glBindVertexArray(bresenhamVAO);
    glBindBuffer(GL_ARRAY_BUFFER, bresenhamVBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(float),
        vertices.data(),
        GL_STATIC_DRAW
    );

    //Draw Pixels
    glPointSize(4.0f);

    glDrawArrays(GL_POINTS, 0, vertices.size() / 2);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void cleanupBresenhamLine()
{
    if (bresenhamVBO != 0)
    {
        glDeleteBuffers(1, &bresenhamVBO);
    }

    if (bresenhamVAO != 0)
    {
        glDeleteVertexArrays(1, &bresenhamVAO);
;    }

    if (bresenhamShaderProgram != 0)
    {
        glDeleteProgram(bresenhamShaderProgram);

        bresenhamVAO = 0;
        bresenhamVBO = 0;
        bresenhamShaderProgram = 0;
    }
}