#include <GL/gl.h>
#include <GL/glut.h>

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0.0, 1.0, 0.0);
    glRectf(-0.30f, -0.20f, -0.10f, 0.00f);
    glRectf(0.0f, -0.20f, 0.20f, 0.00f);
    glRectf(0.30f, -0.20f, 0.50f, 0.00f);

    glRectf(-0.15f, 0.10f, 0.05f, 0.30f);
    glRectf(0.15f, 0.10f, 0.35f, 0.30f);

    glFlush();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitWindowSize(1920, 1080);
    glutCreateWindow("Contoh glRect");
    glutDisplayFunc(display);
    glutMainLoop();
}