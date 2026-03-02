#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <cmath>

const int WINDOW_WIDTH = 1366;
const int WINDOW_HEIGHT = 768;
const float PI = 3.14159265358979323846f;

float t = 0.0f;

void setMaterial(float r, float g, float b, float shininess)
{
    GLfloat ambient[] = {r * 0.2f, g * 0.2f, b * 0.2f, 1.0f};
    GLfloat diffuse[] = {r, g, b, 1.0f};
    GLfloat specular[] = {0.8f, 0.8f, 0.8f, 1.0f};

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
}

void drawGroundGrid(float size, float step)
{
    glDisable(GL_LIGHTING);
    glBegin(GL_QUADS);
    glColor3f(0.05f, 0.07f, 0.08f);
    glVertex3f(-size, 0.0f, -size);
    glVertex3f(size, 0.0f, -size);
    glVertex3f(size, 0.0f, size);
    glVertex3f(-size, 0.0f, size);
    glEnd();

    glLineWidth(1.0f);
    glBegin(GL_LINES);
    for (float x = -size; x <= size; x += step)
    {
        float glow = 0.25f + 0.2f * std::sin(t + x * 0.25f);
        glColor3f(0.0f, glow, 0.45f + glow * 0.6f);
        glVertex3f(x, 0.001f, -size);
        glVertex3f(x, 0.001f, size);
    }

    for (float z = -size; z <= size; z += step)
    {
        float glow = 0.25f + 0.2f * std::cos(t + z * 0.25f);
        glColor3f(0.0f, glow, 0.45f + glow * 0.6f);
        glVertex3f(-size, 0.001f, z);
        glVertex3f(size, 0.001f, z);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

void drawBuilding(float x, float z, float width, float depth, float height)
{
    glPushMatrix();
    glTranslatef(x, height * 0.5f, z);
    glScalef(width, height, depth);
    glutSolidCube(1.0);
    glPopMatrix();

    glDisable(GL_LIGHTING);
    glColor3f(0.2f, 0.9f, 1.0f);
    glBegin(GL_LINES);
    for (float y = 0.5f; y < height; y += 0.5f)
    {
        glVertex3f(x - width * 0.45f, y, z - depth * 0.5f);
        glVertex3f(x + width * 0.45f, y, z - depth * 0.5f);

        glVertex3f(x - width * 0.45f, y, z + depth * 0.5f);
        glVertex3f(x + width * 0.45f, y, z + depth * 0.5f);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

void drawCityRing()
{
    const int count = 24;
    const float radius = 16.0f;

    for (int i = 0; i < count; ++i)
    {
        float angle = 2.0f * PI * static_cast<float>(i) / static_cast<float>(count);
        float x = radius * std::cos(angle);
        float z = radius * std::sin(angle);

        float h = 2.5f + 5.0f * (0.5f + 0.5f * std::sin(angle * 3.0f + t));
        float w = 1.3f + 0.5f * (0.5f + 0.5f * std::cos(angle * 5.0f));
        float d = 1.3f + 0.5f * (0.5f + 0.5f * std::sin(angle * 4.0f));

        setMaterial(0.15f, 0.25f, 0.38f, 64.0f);
        drawBuilding(x, z, w, d, h);
    }
}

void drawCentralTower()
{
    GLUquadric *quad = gluNewQuadric();

    glPushMatrix();
    setMaterial(0.3f, 0.3f, 0.34f, 80.0f);
    glTranslatef(0.0f, 4.0f, 0.0f);
    gluCylinder(quad, 2.0, 1.5, 8.0, 40, 10);

    glTranslatef(0.0f, 0.0f, 0.0f);
    gluDisk(quad, 0.0, 2.0, 40, 1);
    glTranslatef(0.0f, 0.0f, 8.0f);
    gluDisk(quad, 0.0, 1.5, 40, 1);
    glPopMatrix();

    glPushMatrix();
    setMaterial(0.1f, 0.9f, 0.95f, 100.0f);
    glTranslatef(0.0f, 12.5f, 0.0f);
    glutSolidSphere(1.3, 40, 40);
    glPopMatrix();

    for (int i = 0; i < 3; ++i)
    {
        glPushMatrix();
        glTranslatef(0.0f, 5.5f + i * 2.2f, 0.0f);
        glRotatef(t * 55.0f * (i % 2 == 0 ? 1.0f : -1.0f), 0.0f, 1.0f, 0.0f);
        setMaterial(0.2f, 0.7f, 1.0f, 90.0f);
        glutSolidTorus(0.12, 2.5 - i * 0.35, 24, 60);
        glPopMatrix();
    }

    gluDeleteQuadric(quad);
}

void drawOrbitingModules()
{
    for (int i = 0; i < 8; ++i)
    {
        float baseAngle = 2.0f * PI * static_cast<float>(i) / 8.0f;
        float angle = baseAngle + t * (0.5f + 0.2f * i);
        float radius = 5.0f + 1.2f * std::sin(t + i);

        float x = radius * std::cos(angle);
        float z = radius * std::sin(angle);
        float y = 3.0f + 1.5f * std::sin(2.0f * t + i);

        glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(t * 180.0f + i * 20.0f, 1.0f, 1.0f, 0.0f);
        setMaterial(0.85f, 0.35f, 1.0f, 120.0f);
        glutSolidOctahedron();
        glPopMatrix();

        glDisable(GL_LIGHTING);
        glColor3f(0.8f, 0.2f, 1.0f);
        glBegin(GL_LINES);
        glVertex3f(0.0f, 8.0f, 0.0f);
        glVertex3f(x, y, z);
        glEnd();
        glEnable(GL_LIGHTING);
    }
}

void drawFlyingDrones()
{
    for (int i = 0; i < 6; ++i)
    {
        float a = t * 0.8f + i * (2.0f * PI / 6.0f);
        float x = 10.0f * std::cos(a);
        float z = 10.0f * std::sin(a);
        float y = 2.0f + 2.0f * std::sin(2.0f * t + i);

        glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(t * 360.0f, 0.0f, 1.0f, 0.0f);

        setMaterial(1.0f, 0.5f, 0.2f, 90.0f);
        glutSolidSphere(0.35, 24, 24);

        setMaterial(0.9f, 0.9f, 0.95f, 50.0f);
        glScalef(1.8f, 0.1f, 0.1f);
        glutSolidCube(1.0);
        glPopMatrix();
    }
}

void setupLights()
{
    GLfloat amb[] = {0.10f, 0.10f, 0.14f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, amb);

    GLfloat light0Pos[] = {12.0f * std::cos(t * 0.3f), 14.0f, 12.0f * std::sin(t * 0.3f), 1.0f};
    GLfloat light0Diff[] = {0.55f, 0.65f, 0.95f, 1.0f};
    GLfloat light0Spec[] = {0.8f, 0.9f, 1.0f, 1.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, light0Pos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light0Diff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light0Spec);

    GLfloat light1Pos[] = {0.0f, 12.5f, 0.0f, 1.0f};
    GLfloat light1Diff[] = {0.25f, 0.9f, 0.9f, 1.0f};
    GLfloat light1Spec[] = {0.4f, 1.0f, 1.0f, 1.0f};
    glLightfv(GL_LIGHT1, GL_POSITION, light1Pos);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, light1Diff);
    glLightfv(GL_LIGHT1, GL_SPECULAR, light1Spec);
}

void display()
{
    float bgPulse = 0.5f + 0.5f * std::sin(t * 0.15f);
    glClearColor(0.01f, 0.02f + 0.04f * bgPulse, 0.06f + 0.09f * bgPulse, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float camRadius = 30.0f;
    float camX = camRadius * std::cos(t * 0.18f);
    float camZ = camRadius * std::sin(t * 0.18f);
    float camY = 12.0f + 2.5f * std::sin(t * 0.5f);
    gluLookAt(camX, camY, camZ,
              0.0f, 4.0f, 0.0f,
              0.0f, 1.0f, 0.0f);

    setupLights();

    drawGroundGrid(28.0f, 1.5f);
    drawCityRing();
    drawCentralTower();
    drawOrbitingModules();
    drawFlyingDrones();

    glutSwapBuffers();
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
    gluPerspective(60.0, static_cast<double>(width) / static_cast<double>(height), 0.1, 200.0);
    glMatrixMode(GL_MODELVIEW);
}

void timer(int)
{
    t += 0.016f;
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void keyboard(unsigned char key, int, int)
{
    if (key == 27)
    {
        std::exit(0);
    }
}

void initialize()
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glShadeModel(GL_SMOOTH);

    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
}

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutCreateWindow("OpenGL 3D Kompleks - Futuristic Nexus City");

    initialize();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}
