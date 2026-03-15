#include <GL/gl.h>
#include <GL/glut.h>
#include <cmath>
using namespace std;

float viewLeft = -1.0f;
float viewRight = 1.0f;
float viewBottom = -1.0f;
float viewTop = 1.0f;

void reshape(int width, int height)
{
    if (height == 0)
    {
        height = 1;
    }

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float aspect = static_cast<float>(width) / static_cast<float>(height);
    if (aspect >= 1.0f)
    {
        viewLeft = -aspect;
        viewRight = aspect;
        viewBottom = -1.0f;
        viewTop = 1.0f;
        glOrtho(-aspect, aspect, -1.0f, 1.0f, -1.0f, 1.0f);
    }
    else
    {
        viewLeft = -1.0f;
        viewRight = 1.0f;
        viewBottom = -1.0f / aspect;
        viewTop = 1.0f / aspect;
        glOrtho(-1.0f, 1.0f, -1.0f / aspect, 1.0f / aspect, -1.0f, 1.0f);
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void drawCircle(float centerX, float centerY, float radius, int segments)
{
    glBegin(GL_POLYGON);
    for (int i = 0; i < segments; ++i)
    {
        float theta = 2.0f * 3.1415926f * static_cast<float>(i) / static_cast<float>(segments);
        float x = centerX + radius * cos(theta);
        float y = centerY + radius * sin(theta);
        glVertex2f(x, y);
    }
    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Langit
    glColor3f(0.53f, 0.81f, 0.98f);
    glBegin(GL_QUADS);
    glVertex2f(viewLeft, 0.2f);
    glVertex2f(viewRight, 0.2f);
    glVertex2f(viewRight, viewTop);
    glVertex2f(viewLeft, viewTop);
    glEnd();

    // Matahari
    glColor3f(1.0f, 0.90f, 0.20f);
    drawCircle(0.75f, 0.75f, 0.12f, 100);

    // Jalan
    glColor3f(0.25f, 0.25f, 0.25f);
    glBegin(GL_QUADS);
    glVertex2f(viewLeft, viewBottom);
    glVertex2f(viewRight, viewBottom);
    glVertex2f(viewRight, -0.2f);
    glVertex2f(viewLeft, -0.2f);
    glEnd();

    // Garis putih putus-putus di jalan
    glColor3f(1.0f, 1.0f, 1.0f);
    for (float x = viewLeft + 0.1f; x <= viewRight - 0.2f; x += 0.3f)
    {
        glBegin(GL_QUADS);
        glVertex2f(x, -0.62f);
        glVertex2f(x + 0.16f, -0.62f);
        glVertex2f(x + 0.16f, -0.56f);
        glVertex2f(x, -0.56f);
        glEnd();
    }

    // Rumput
    glColor3f(0.20f, 0.70f, 0.20f);
    glBegin(GL_QUADS);
    glVertex2f(viewLeft, -0.2f);
    glVertex2f(viewRight, -0.2f);
    glVertex2f(viewRight, 0.2f);
    glVertex2f(viewLeft, 0.2f);
    glEnd();

    // Badan mobil
    glColor3f(0.88f, 0.12f, 0.12f);
    glBegin(GL_QUADS);
    glVertex2f(-0.55f, -0.25f);
    glVertex2f(0.55f, -0.25f);
    glVertex2f(0.55f, 0.05f);
    glVertex2f(-0.55f, 0.05f);
    glEnd();

    // Atap mobil
    glColor3f(0.80f, 0.10f, 0.10f);
    glBegin(GL_QUADS);
    glVertex2f(-0.30f, 0.05f);
    glVertex2f(0.25f, 0.05f);
    glVertex2f(0.10f, 0.25f);
    glVertex2f(-0.20f, 0.25f);
    glEnd();

    // Kaca depan-belakang
    glColor3f(0.75f, 0.90f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-0.17f, 0.07f);
    glVertex2f(0.08f, 0.07f);
    glVertex2f(0.00f, 0.22f);
    glVertex2f(-0.14f, 0.22f);
    glEnd();

    // Ban kiri
    glColor3f(0.05f, 0.05f, 0.05f);
    drawCircle(-0.30f, -0.25f, 0.12f, 60);

    // Ban kanan
    drawCircle(0.30f, -0.25f, 0.12f, 60);

    // Velg
    glColor3f(0.75f, 0.75f, 0.75f);
    drawCircle(-0.30f, -0.25f, 0.05f, 40);
    drawCircle(0.30f, -0.25f, 0.05f, 40);

    glFlush();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1000, 650);
    glutCreateWindow("Mobil 2D dan Latar");

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();

    return 0;
}
