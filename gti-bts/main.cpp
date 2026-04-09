#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <cstdlib>

namespace
{
    bool gUsePerspective = true;
    int gWindowWidth = 960;
    int gWindowHeight = 640;

    void SetProjection()
    {
        const float aspect = (gWindowHeight == 0) ? 1.0f : static_cast<float>(gWindowWidth) / static_cast<float>(gWindowHeight);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();

        if (gUsePerspective)
        {
            gluPerspective(60.0, aspect, 0.1, 200.0);
        }
        else
        {
            const float orthoSize = 12.0f;
            glOrtho(-orthoSize * aspect, orthoSize * aspect, -orthoSize, orthoSize, -100.0, 100.0);
        }

        glMatrixMode(GL_MODELVIEW);
    }

    void DrawGrid(const int halfSize, const float step)
    {
        glColor3f(0.35f, 0.35f, 0.35f);
        glBegin(GL_LINES);
        for (int i = -halfSize; i <= halfSize; ++i)
        {
            const float k = i * step;
            glVertex3f(k, 0.0f, -halfSize * step);
            glVertex3f(k, 0.0f, halfSize * step);

            glVertex3f(-halfSize * step, 0.0f, k);
            glVertex3f(halfSize * step, 0.0f, k);
        }
        glEnd();
    }

    void DrawReferenceCube()
    {
        glPushMatrix();
        glTranslatef(0.0f, 1.0f, 0.0f);
        glColor3f(0.92f, 0.32f, 0.18f);
        glutSolidCube(2.0);
        glPopMatrix();
    }

    void Display()
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glLoadIdentity();

        if (gUsePerspective)
        {
            gluLookAt(10.0, 8.0, 10.0,
                      0.0, 0.0, 0.0,
                      0.0, 1.0, 0.0);
        }
        else
        {
            // Top-down orthographic view; up vector uses -Z to avoid parallel direction.
            gluLookAt(0.0, 20.0, 0.0,
                      0.0, 0.0, 0.0,
                      0.0, 0.0, -1.0);
        }

        DrawGrid(20, 1.0f);
        DrawReferenceCube();

        glutSwapBuffers();
    }

    void Reshape(int width, int height)
    {
        if (width <= 0 || height <= 0)
        {
            return;
        }

        gWindowWidth = width;
        gWindowHeight = height;

        glViewport(0, 0, width, height);
        SetProjection();
    }

    void UpdateWindowTitle()
    {
        if (gUsePerspective)
        {
            glutSetWindowTitle("GTI BTS - Perspective (Tab to toggle)");
        }
        else
        {
            glutSetWindowTitle("GTI BTS - Orthographic (Tab to toggle)");
        }
    }

    void Keyboard(unsigned char key, int, int)
    {
        if (key == 27)
        {
            std::exit(0);
        }

        if (key == '\t')
        {
            gUsePerspective = !gUsePerspective;
            SetProjection();
            UpdateWindowTitle();
            glutPostRedisplay();
        }
    }

    void InitGL()
    {
        glClearColor(0.08f, 0.09f, 0.12f, 1.0f);
        glEnable(GL_DEPTH_TEST);
    }
} // namespace

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(gWindowWidth, gWindowHeight);
    glutCreateWindow("GTI BTS - Perspective (Tab to toggle)");

    InitGL();
    SetProjection();

    glutDisplayFunc(Display);
    glutReshapeFunc(Reshape);
    glutKeyboardFunc(Keyboard);

    glutMainLoop();
    return 0;
}
