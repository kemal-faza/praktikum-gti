#include <GL/glut.h>
#include <cstdlib>

float angleY = 35.0f;

void initGL()
{
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.08f, 0.10f, 0.14f, 1.0f);
}

void drawAxis(float length)
{
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    // X axis (red)
    glColor3f(1.0f, 0.2f, 0.2f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(length, 0.0f, 0.0f);

    // Y axis (green)
    glColor3f(0.2f, 1.0f, 0.2f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, length, 0.0f);

    // Z axis (blue)
    glColor3f(0.2f, 0.5f, 1.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, length);
    glEnd();
}

void drawPlane(float size)
{
    // Grid lines on XZ axis (y = 0)
    const int divisions = 20;
    const float step = (size * 2.0f) / static_cast<float>(divisions);

    glLineWidth(1.0f);
    glColor3f(0.62f, 0.70f, 0.82f);
    glBegin(GL_LINES);
    for (int i = 0; i <= divisions; ++i)
    {
        const float p = -size + i * step;

        // Lines parallel to Z axis
        glVertex3f(p, 0.0f, -size);
        glVertex3f(p, 0.0f, size);

        // Lines parallel to X axis
        glVertex3f(-size, 0.0f, p);
        glVertex3f(size, 0.0f, p);
    }
    glEnd();

    // Grid border
    glLineWidth(2.0f);
    glColor3f(0.05f, 0.07f, 0.10f);
    glBegin(GL_LINE_LOOP);
    glVertex3f(-size, 0.0f, -size);
    glVertex3f(size, 0.0f, -size);
    glVertex3f(size, 0.0f, size);
    glVertex3f(-size, 0.0f, size);
    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Camera
    gluLookAt(6.0, 4.5, 6.0,
              0.0, 0.0, 0.0,
              0.0, 1.0, 0.0);

    glRotatef(angleY, 0.0f, 1.0f, 0.0f);

    drawAxis(3.0f);
    drawPlane(2.5f);

    glutSwapBuffers();
}

void reshape(int w, int h)
{
    if (h == 0)
        h = 1;
    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, static_cast<double>(w) / h, 0.1, 100.0);
}

void keyboard(unsigned char key, int, int)
{
    if (key == 27 || key == 'q' || key == 'Q')
    {
        std::exit(0);
    }
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900, 600);
    glutCreateWindow("Create Plane - OpenGL");

    initGL();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
