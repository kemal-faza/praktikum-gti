#include <GL/gl.h>
#include <GL/glut.h>
#include <cmath>

const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const float PI = 3.14159265358979323846f;

float timeValue = 0.0f;

void drawCircle(float centerX, float centerY, float radius, int segments)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(centerX, centerY);
    for (int i = 0; i <= segments; ++i)
    {
        float angle = 2.0f * PI * static_cast<float>(i) / static_cast<float>(segments);
        float x = centerX + radius * std::cos(angle);
        float y = centerY + radius * std::sin(angle);
        glVertex2f(x, y);
    }
    glEnd();
}

void drawSkyGradient(float dayFactor)
{
    glBegin(GL_QUADS);
    glColor3f(0.05f + 0.25f * dayFactor, 0.06f + 0.45f * dayFactor, 0.18f + 0.65f * dayFactor);
    glVertex2f(-1.0f, 1.0f);
    glVertex2f(1.0f, 1.0f);

    glColor3f(0.02f + 0.35f * dayFactor, 0.04f + 0.50f * dayFactor, 0.10f + 0.75f * dayFactor);
    glVertex2f(1.0f, 0.05f);
    glVertex2f(-1.0f, 0.05f);
    glEnd();
}

void drawGround(float dayFactor)
{
    glBegin(GL_QUADS);
    glColor3f(0.06f + 0.10f * dayFactor, 0.22f + 0.35f * dayFactor, 0.07f + 0.13f * dayFactor);
    glVertex2f(-1.0f, 0.05f);
    glVertex2f(1.0f, 0.05f);

    glColor3f(0.03f + 0.05f * dayFactor, 0.14f + 0.18f * dayFactor, 0.04f + 0.07f * dayFactor);
    glVertex2f(1.0f, -1.0f);
    glVertex2f(-1.0f, -1.0f);
    glEnd();
}

void drawMountain(float xLeft, float yBase, float width, float height, float r, float g, float b)
{
    glBegin(GL_TRIANGLES);
    glColor3f(r * 0.75f, g * 0.75f, b * 0.75f);
    glVertex2f(xLeft, yBase);

    glColor3f(r, g, b);
    glVertex2f(xLeft + width * 0.5f, yBase + height);

    glColor3f(r * 0.6f, g * 0.6f, b * 0.6f);
    glVertex2f(xLeft + width, yBase);
    glEnd();
}

void drawRoad(float dayFactor)
{
    glBegin(GL_QUADS);
    glColor3f(0.10f + 0.20f * dayFactor, 0.10f + 0.20f * dayFactor, 0.12f + 0.20f * dayFactor);
    glVertex2f(-0.14f, -0.1f);
    glVertex2f(0.14f, -0.1f);
    glColor3f(0.03f + 0.13f * dayFactor, 0.03f + 0.13f * dayFactor, 0.05f + 0.13f * dayFactor);
    glVertex2f(0.72f, -1.0f);
    glVertex2f(-0.72f, -1.0f);
    glEnd();

    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glColor3f(0.8f, 0.8f, 0.2f);
    glVertex2f(0.0f, -0.12f);
    glVertex2f(0.0f, -0.28f);

    glVertex2f(0.0f, -0.36f);
    glVertex2f(0.0f, -0.52f);

    glVertex2f(0.0f, -0.60f);
    glVertex2f(0.0f, -0.78f);
    glEnd();
}

void drawTree(float x, float y, float scale, float dayFactor)
{
    glBegin(GL_QUADS);
    glColor3f(0.22f, 0.11f, 0.05f);
    glVertex2f(x - 0.015f * scale, y - 0.12f * scale);
    glVertex2f(x + 0.015f * scale, y - 0.12f * scale);
    glVertex2f(x + 0.015f * scale, y + 0.02f * scale);
    glVertex2f(x - 0.015f * scale, y + 0.02f * scale);
    glEnd();

    glColor3f(0.08f + 0.05f * dayFactor, 0.35f + 0.40f * dayFactor, 0.08f + 0.08f * dayFactor);
    drawCircle(x, y + 0.06f * scale, 0.06f * scale, 40);
    drawCircle(x - 0.04f * scale, y + 0.03f * scale, 0.05f * scale, 40);
    drawCircle(x + 0.04f * scale, y + 0.03f * scale, 0.05f * scale, 40);
}

void drawHouse(float dayFactor)
{
    glBegin(GL_QUADS);
    glColor3f(0.62f, 0.45f, 0.30f);
    glVertex2f(-0.32f, -0.05f);
    glVertex2f(-0.02f, -0.05f);
    glVertex2f(-0.02f, 0.20f);
    glVertex2f(-0.32f, 0.20f);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.36f, 0.12f, 0.09f);
    glVertex2f(-0.35f, 0.20f);
    glVertex2f(0.01f, 0.20f);
    glVertex2f(-0.17f, 0.35f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.25f, 0.12f, 0.05f);
    glVertex2f(-0.22f, -0.05f);
    glVertex2f(-0.12f, -0.05f);
    glVertex2f(-0.12f, 0.08f);
    glVertex2f(-0.22f, 0.08f);
    glEnd();

    float windowGlow = 0.2f + 0.8f * (1.0f - dayFactor);
    glBegin(GL_QUADS);
    glColor3f(0.1f + 0.9f * windowGlow, 0.1f + 0.8f * windowGlow, 0.2f + 0.4f * dayFactor);
    glVertex2f(-0.29f, 0.05f);
    glVertex2f(-0.24f, 0.05f);
    glVertex2f(-0.24f, 0.12f);
    glVertex2f(-0.29f, 0.12f);

    glVertex2f(-0.10f, 0.05f);
    glVertex2f(-0.05f, 0.05f);
    glVertex2f(-0.05f, 0.12f);
    glVertex2f(-0.10f, 0.12f);
    glEnd();
}

void drawCloud(float xOffset, float y, float scale, float alpha)
{
    glColor4f(1.0f, 1.0f, 1.0f, alpha);
    drawCircle(xOffset, y, 0.07f * scale, 36);
    drawCircle(xOffset + 0.07f * scale, y + 0.02f * scale, 0.06f * scale, 36);
    drawCircle(xOffset - 0.07f * scale, y + 0.01f * scale, 0.055f * scale, 36);
    drawCircle(xOffset + 0.14f * scale, y, 0.05f * scale, 36);
}

void drawStars(float intensity)
{
    if (intensity <= 0.01f)
    {
        return;
    }

    const float stars[][2] = {
        {-0.85f, 0.85f}, {-0.72f, 0.72f}, {-0.55f, 0.88f}, {-0.41f, 0.75f}, {-0.23f, 0.91f}, {-0.10f, 0.80f}, {0.08f, 0.86f}, {0.21f, 0.72f}, {0.39f, 0.90f}, {0.52f, 0.77f}, {0.68f, 0.84f}, {0.82f, 0.73f}, {0.90f, 0.92f}};

    glPointSize(3.0f);
    glBegin(GL_POINTS);
    glColor3f(0.7f * intensity, 0.8f * intensity, 1.0f * intensity);
    for (int i = 0; i < 13; ++i)
    {
        glVertex2f(stars[i][0], stars[i][1]);
    }
    glEnd();
}

void drawSunMoon(float dayFactor)
{
    float orbitX = 0.75f * std::cos(timeValue * 0.25f - 1.0f);
    float orbitY = 0.55f * std::sin(timeValue * 0.25f - 1.0f) + 0.35f;

    glColor3f(1.0f, 0.8f, 0.15f);
    drawCircle(orbitX, orbitY, 0.08f, 64);

    for (int i = 0; i < 12; ++i)
    {
        float angle = (2.0f * PI / 12.0f) * static_cast<float>(i) + timeValue;
        float x1 = orbitX + std::cos(angle) * 0.10f;
        float y1 = orbitY + std::sin(angle) * 0.10f;
        float x2 = orbitX + std::cos(angle) * 0.14f;
        float y2 = orbitY + std::sin(angle) * 0.14f;

        glLineWidth(2.0f);
        glBegin(GL_LINES);
        glColor3f(1.0f, 0.7f + 0.2f * dayFactor, 0.2f);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glEnd();
    }
}

void display()
{
    float cycle = 0.5f * (std::sin(timeValue * 0.2f) + 1.0f);
    float dayFactor = cycle;
    float nightFactor = 1.0f - dayFactor;

    glClear(GL_COLOR_BUFFER_BIT);

    drawSkyGradient(dayFactor);
    drawStars(nightFactor);
    drawSunMoon(dayFactor);

    float cloudShift = std::fmod(timeValue * 0.08f, 2.4f) - 1.2f;
    drawCloud(cloudShift - 0.50f, 0.70f, 1.1f, 0.75f);
    drawCloud(-cloudShift + 0.20f, 0.62f, 0.85f, 0.70f);

    drawMountain(-1.10f, 0.05f, 0.95f, 0.55f, 0.20f, 0.28f, 0.25f);
    drawMountain(-0.55f, 0.05f, 0.90f, 0.65f, 0.24f, 0.32f, 0.30f);
    drawMountain(0.05f, 0.05f, 1.00f, 0.58f, 0.18f, 0.25f, 0.24f);

    drawGround(dayFactor);
    drawRoad(dayFactor);
    drawHouse(dayFactor);
    drawTree(-0.55f, -0.02f, 1.2f, dayFactor);
    drawTree(-0.72f, -0.03f, 1.0f, dayFactor);
    drawTree(0.35f, -0.02f, 1.25f, dayFactor);
    drawTree(0.55f, -0.05f, 0.95f, dayFactor);

    glutSwapBuffers();
}

void timer(int)
{
    timeValue += 0.03f;
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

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
        glOrtho(-aspect, aspect, -1.0f, 1.0f, -1.0f, 1.0f);
    }
    else
    {
        glOrtho(-1.0f, 1.0f, -1.0f / aspect, 1.0f / aspect, -1.0f, 1.0f);
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void initialize()
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
}

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutCreateWindow("Tampilan OpenGL Kompleks - Pemandangan Interaktif");

    initialize();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}
