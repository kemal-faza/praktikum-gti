#include <GL/gl.h>
#include <GL/glut.h>
#include <cmath>

void drawCircle(float centerX, float centerY, float radius, int segments)
{
    glBegin(GL_POLYGON);
    for (int i = 0; i < segments; ++i)
    {
        float theta = 2.0f * 3.1415926f * static_cast<float>(i) / static_cast<float>(segments);
        float x = centerX + radius * std::cos(theta);
        float y = centerY + radius * std::sin(theta);
        glVertex2f(x, y);
    }
    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Lingkaran hijau di tengah layar
    glColor3f(0.0f, 0.8f, 0.2f);
    drawCircle(0.0f, 0.0f, 0.35f, 100);

    glFlush();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(900, 600);
    glutCreateWindow("Lingkaran 2D");

    glClearColor(0.95f, 0.95f, 1.0f, 1.0f);

    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
