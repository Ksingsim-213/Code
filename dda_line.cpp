#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

#include <glad/glad.h>
#include "dda_line.h"

// OpenGL Objects
GLuint shaderProgram = 0;
GLuint VAO = 0;
GLuint VBO = 0;

// Vertex Shader
const char* vertexShaderSource = R"(
#version 330 core

layout (location = 0) in vec2 aPos;

void main()
{
    gl_Position = vec4(aPos, 0.0, 1.0);
}
)";

// Fragment Shader
const char* fragmentShaderSource = R"(
#version 330 core

out vec4 FragColor;

void main()
{
    FragColor = vec4(0.0, 0.7, 1.0, 1.0);
}
)";

// Compile Shader
GLuint compileShader(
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

// Initialize DDA
bool initDDALine()
{
    // Compile Vertex Shader
    GLuint vertexShader = compileShader(
        GL_VERTEX_SHADER,
        vertexShaderSource
    );

    if (vertexShader == 0)
        return false;

    // Compile Fragment Shader
    GLuint fragmentShader = compileShader(
        GL_FRAGMENT_SHADER,
        fragmentShaderSource
    );

    if (fragmentShader == 0)
    {
        glDeleteShader(vertexShader);
        return false;
    }

    // Create Shader Program
    shaderProgram = glCreateProgram();

    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);

    glLinkProgram(shaderProgram);

    GLint success;
    glGetProgramiv(
        shaderProgram,
        GL_LINK_STATUS,
        &success
    );

    if (!success)
    {
        char infoLog[512];

        glGetProgramInfoLog(
            shaderProgram, 512, nullptr, infoLog
        );

        std::cout << "Link Error:\n"
                  << infoLog << std::endl;

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        glDeleteProgram(shaderProgram);

        shaderProgram = 0;
        return false;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // Create VAO and VBO
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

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

    std::cout << "DDA Initialized Successfully"
              << std::endl;

    return true;
}

// Draw DDA Line
void drawDDALine(
    float x0,
    float y0,
    float x1,
    float y1,
    int width,
    int height)
{
    float dx = x1 - x0;
    float dy = y1 - y0;

    // Calculate Steps
    int steps = static_cast<int>(
        std::ceil(
            std::max(
                std::abs(dx),
                std::abs(dy)
            )
        )
    );

    float xIncrement = 0.0f;
    float yIncrement = 0.0f;

    if (steps > 0)
    {
        xIncrement = dx / steps;
        yIncrement = dy / steps;
    }

    float x = x0;
    float y = y0;

    // Store Pixel Coordinates
    std::vector<float> vertices;

    for (int i = 0; i <= steps; i++)
    {
        // Round Pixel Coordinates
        float pixelX = std::round(x);
        float pixelY = std::round(y);

        // Convert Window Coordinates to NDC
        float ndcX =
            (2.0f * (pixelX + 0.5f) / width) - 1.0f;

        float ndcY =
            1.0f - (2.0f * (pixelY + 0.5f) / height);

        vertices.push_back(ndcX);
        vertices.push_back(ndcY);

        // Next Pixel
        x += xIncrement;
        y += yIncrement;
    }

    // Send Data to GPU
    glUseProgram(shaderProgram);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(float),
        vertices.data(),
        GL_DYNAMIC_DRAW
    );

    // Draw Pixels
    glPointSize(1.0f);

    glDrawArrays(
        GL_POINTS,
        0,
        static_cast<GLsizei>(vertices.size() / 2)
    );

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

// Cleanup DDA
void cleanupDDALine()
{
    if (VBO != 0)
        glDeleteBuffers(1, &VBO);

    if (VAO != 0)
        glDeleteVertexArrays(1, &VAO);

    if (shaderProgram != 0)
        glDeleteProgram(shaderProgram);
}