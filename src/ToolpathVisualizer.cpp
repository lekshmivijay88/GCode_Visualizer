#include "ToolpathVisualizer.hpp"
#include <GLFW/glfw3.h>
#include <cmath>
#include <iostream>

void drawArc(double startX, double startY, double endX, double endY, 
             double centerX, double centerY, bool clockwise) 
{
    const int segments = 90;
    double radiusStart = sqrt((startX - centerX)*(startX - centerX) + (startY - centerY)*(startY - centerY));
    double radiusEnd   = sqrt((endX - centerX)*(endX - centerX) + (endY - centerY)*(endY - centerY));
    double radius = (radiusStart + radiusEnd) / 2.0;

    double startAngle = atan2(startY - centerY, startX - centerX);
    double endAngle   = atan2(endY - centerY, endX - centerX);

    double deltaAngle = endAngle - startAngle;

    if (clockwise) {
        if (deltaAngle >= 0) deltaAngle -= 2 * M_PI;
    } else {
        if (deltaAngle <= 0) deltaAngle += 2 * M_PI;
    }

    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= segments; ++i) {
        double t = static_cast<double>(i) / segments;
        double angle = startAngle + t * deltaAngle;
        double x = centerX + radius * cos(angle);
        double y = centerY + radius * sin(angle);
        glVertex2f(x, y);
    }
    glEnd();
}


void ToolpathVisualizer::run(const std::vector<Move>& moves) {
    if (!glfwInit()) throw std::runtime_error("Failed to initialize GLFW");

    GLFWwindow* window = glfwCreateWindow(800, 600, "CNC G-code Visualizer", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        throw std::runtime_error("Failed to create window");
    }
    glfwMakeContextCurrent(window);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-30, 220, -70, 150, -1, 1);

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);

        for (size_t i = 1; i < moves.size(); ++i) {
            const auto& prev = moves[i - 1];
            const auto& curr = moves[i];

            if (curr.cmd == "G0") glColor3f(0.6f, 0.6f, 0.6f); //gray for rapid moves
            else if (curr.cmd == "G1") glColor3f(0.0f, 0.8f, 0.0f);//green for linear moves
            else if (curr.cmd == "G2") glColor3f(0.1f, 0.0f, 0.0f);//red for clockwise arcs
            else if (curr.cmd == "G3") glColor3f(1.0f, 0.6f, 0.0f);//orange for counter-clockwise arcs
            else glColor3f(0.2f, 0.4f, 1.0f);//blue for others

            if (curr.cmd == "G2" || curr.cmd == "G3") {
                if (curr.i && curr.j) {
                    double cx = prev.x + *curr.i;
                    double cy = prev.y + *curr.j;
                    drawArc(prev.x, prev.y, curr.x, curr.y, cx, cy, curr.cmd == "G2");
                }
            } else {
                glBegin(GL_LINES);
                glVertex2f(prev.x, prev.y);
                glVertex2f(curr.x, curr.y);
                glEnd();
            }
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
}
