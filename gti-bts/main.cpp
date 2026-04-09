#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <cmath>
#include <cctype>
#include <cstdlib>

namespace
{
    bool gUsePerspective = true;
    int gWindowWidth = 960;
    int gWindowHeight = 640;
    constexpr int kGridHalfSize = 20;
    constexpr float kGridStep = 1.0f;
    constexpr float kOrthoSize = 12.0f;
    constexpr float kObjectMoveLimit = 19.0f;

    struct Vec3
    {
        float x;
        float y;
        float z;
    };

    float gCameraX = 0.0f;
    float gCameraY = 2.0f;
    float gCameraZ = 18.0f;
    float gCameraYaw = 0.0f;
    float gCameraPitch = 0.0f;
    float gObjectPosX = 0.0f;
    float gObjectPosZ = 0.0f;
    bool gIsDragging = false;
    int gLastMouseX = 0;
    int gLastMouseY = 0;

    bool gKeyDown[256] = {false};

    constexpr float kPi = 3.14159265358979323846f;

    float ToRadians(const float degree)
    {
        return degree * (kPi / 180.0f);
    }

    float Clamp(const float value, const float minValue, const float maxValue)
    {
        if (value < minValue)
        {
            return minValue;
        }
        if (value > maxValue)
        {
            return maxValue;
        }
        return value;
    }

    void ClampObjectPosition()
    {
        gObjectPosX = Clamp(gObjectPosX, -kObjectMoveLimit, kObjectMoveLimit);
        gObjectPosZ = Clamp(gObjectPosZ, -kObjectMoveLimit, kObjectMoveLimit);
    }

    Vec3 GetCameraDirection()
    {
        const float yawRad = ToRadians(gCameraYaw);
        const float pitchRad = ToRadians(gCameraPitch);

        Vec3 direction;
        direction.x = std::sin(yawRad) * std::cos(pitchRad);
        direction.y = std::sin(pitchRad);
        direction.z = -std::cos(yawRad) * std::cos(pitchRad);
        return direction;
    }

    void SetCameraFromEyeTarget(const Vec3 eye, const Vec3 target)
    {
        const float dx = target.x - eye.x;
        const float dy = target.y - eye.y;
        const float dz = target.z - eye.z;
        const float length = std::sqrt(dx * dx + dy * dy + dz * dz);

        if (length <= 0.0001f)
        {
            return;
        }

        gCameraX = eye.x;
        gCameraY = eye.y;
        gCameraZ = eye.z;

        gCameraPitch = std::asin(dy / length) * 180.0f / kPi;
        gCameraYaw = std::atan2(dx, -dz) * 180.0f / kPi;
    }

    void ApplyPerspectivePreset(const int preset)
    {
        if (preset == 1)
        {
            // 1-point perspective: camera faces straight toward scene depth axis.
            SetCameraFromEyeTarget({0.0f, 2.0f, 18.0f}, {0.0f, 2.0f, 0.0f});
        }
        else if (preset == 2)
        {
            // 2-point perspective: camera views from corner with level horizon.
            SetCameraFromEyeTarget({14.0f, 2.0f, 14.0f}, {0.0f, 2.0f, 0.0f});
        }
        else if (preset == 3)
        {
            // 3-point perspective: high-angle view looking down at the scene center.
            SetCameraFromEyeTarget({14.0f, 14.0f, 14.0f}, {0.0f, 0.0f, 0.0f});
        }
    }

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
            glOrtho(-kOrthoSize * aspect, kOrthoSize * aspect, -kOrthoSize, kOrthoSize, -100.0, 100.0);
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
        glTranslatef(gObjectPosX, 1.0f, gObjectPosZ);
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
            const Vec3 dir = GetCameraDirection();
            gluLookAt(gCameraX, gCameraY, gCameraZ,
                      gCameraX + dir.x, gCameraY + dir.y, gCameraZ + dir.z,
                      0.0, 1.0, 0.0);
        }
        else
        {
            // Top-down orthographic view; up vector uses -Z to avoid parallel direction.
            gluLookAt(0.0, 20.0, 0.0,
                      0.0, 0.0, 0.0,
                      0.0, 0.0, -1.0);
        }

        DrawGrid(kGridHalfSize, kGridStep);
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
            glutSetWindowTitle("GTI BTS - Perspective | Tab Toggle | 1/2/3 Preset | WASD+QE Move | Hold Left Click + Drag Look");
        }
        else
        {
            glutSetWindowTitle("GTI BTS - Orthographic Edit | Tab Toggle | WASD Move Object | Left Drag Move Object");
        }
    }

    void KeyboardDown(unsigned char key, int, int)
    {
        const unsigned char lowered = static_cast<unsigned char>(std::tolower(key));

        if (key == 27)
        {
            std::exit(0);
        }

        if (key == '\t')
        {
            gUsePerspective = !gUsePerspective;
            gIsDragging = false;
            glutSetCursor(GLUT_CURSOR_LEFT_ARROW);
            SetProjection();
            UpdateWindowTitle();
            glutPostRedisplay();
            return;
        }

        if (key >= '1' && key <= '3')
        {
            gUsePerspective = true;
            ApplyPerspectivePreset(key - '0');
            gIsDragging = false;
            glutSetCursor(GLUT_CURSOR_LEFT_ARROW);
            SetProjection();
            UpdateWindowTitle();
            glutPostRedisplay();
            return;
        }

        gKeyDown[lowered] = true;
    }

    void KeyboardUp(unsigned char key, int, int)
    {
        const unsigned char lowered = static_cast<unsigned char>(std::tolower(key));
        gKeyDown[lowered] = false;
    }

    void MouseLook(int x, int y)
    {
        if (!gIsDragging)
        {
            return;
        }

        const int deltaX = x - gLastMouseX;
        const int deltaY = y - gLastMouseY;
        gLastMouseX = x;
        gLastMouseY = y;

        const float sensitivity = 0.17f;
        if (deltaX == 0 && deltaY == 0)
        {
            return;
        }

        if (gUsePerspective)
        {
            gCameraYaw -= deltaX * sensitivity;
            gCameraPitch += deltaY * sensitivity;
            gCameraPitch = Clamp(gCameraPitch, -85.0f, 85.0f);
        }
        else
        {
            const float aspect = (gWindowHeight == 0) ? 1.0f : static_cast<float>(gWindowWidth) / static_cast<float>(gWindowHeight);
            const float worldPerPixelX = (2.0f * kOrthoSize * aspect) / static_cast<float>(gWindowWidth);
            const float worldPerPixelZ = (2.0f * kOrthoSize) / static_cast<float>(gWindowHeight);

            gObjectPosX += deltaX * worldPerPixelX;
            gObjectPosZ += deltaY * worldPerPixelZ;
            ClampObjectPosition();
        }

        glutPostRedisplay();
    }

    void MouseButton(int button, int state, int x, int y)
    {
        if (button != GLUT_LEFT_BUTTON)
        {
            return;
        }

        if (state == GLUT_DOWN)
        {
            gIsDragging = true;
            gLastMouseX = x;
            gLastMouseY = y;
            glutSetCursor(GLUT_CURSOR_INFO);
        }
        else if (state == GLUT_UP)
        {
            gIsDragging = false;
            glutSetCursor(GLUT_CURSOR_LEFT_ARROW);
        }
    }

    void Idle()
    {
        bool changed = false;

        if (gUsePerspective)
        {
            const float moveSpeed = 0.18f;
            const float yawRad = ToRadians(gCameraYaw);
            const float forwardX = std::sin(yawRad);
            const float forwardZ = -std::cos(yawRad);
            const float rightX = std::cos(yawRad);
            const float rightZ = std::sin(yawRad);

            if (gKeyDown[static_cast<unsigned char>('w')])
            {
                gCameraX += forwardX * moveSpeed;
                gCameraZ += forwardZ * moveSpeed;
                changed = true;
            }
            if (gKeyDown[static_cast<unsigned char>('s')])
            {
                gCameraX -= forwardX * moveSpeed;
                gCameraZ -= forwardZ * moveSpeed;
                changed = true;
            }
            if (gKeyDown[static_cast<unsigned char>('a')])
            {
                gCameraX -= rightX * moveSpeed;
                gCameraZ -= rightZ * moveSpeed;
                changed = true;
            }
            if (gKeyDown[static_cast<unsigned char>('d')])
            {
                gCameraX += rightX * moveSpeed;
                gCameraZ += rightZ * moveSpeed;
                changed = true;
            }
            if (gKeyDown[static_cast<unsigned char>('q')])
            {
                gCameraY -= moveSpeed;
                changed = true;
            }
            if (gKeyDown[static_cast<unsigned char>('e')])
            {
                gCameraY += moveSpeed;
                changed = true;
            }
        }
        else
        {
            const float editMoveSpeed = 0.18f;
            if (gKeyDown[static_cast<unsigned char>('w')])
            {
                gObjectPosZ -= editMoveSpeed;
                changed = true;
            }
            if (gKeyDown[static_cast<unsigned char>('s')])
            {
                gObjectPosZ += editMoveSpeed;
                changed = true;
            }
            if (gKeyDown[static_cast<unsigned char>('a')])
            {
                gObjectPosX -= editMoveSpeed;
                changed = true;
            }
            if (gKeyDown[static_cast<unsigned char>('d')])
            {
                gObjectPosX += editMoveSpeed;
                changed = true;
            }

            if (changed)
            {
                ClampObjectPosition();
            }
        }

        if (changed)
        {
            glutPostRedisplay();
        }
    }

    void InitGL()
    {
        ApplyPerspectivePreset(1);
        glClearColor(0.08f, 0.09f, 0.12f, 1.0f);
        glEnable(GL_DEPTH_TEST);
        glutIgnoreKeyRepeat(1);
        glutSetCursor(GLUT_CURSOR_LEFT_ARROW);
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
    UpdateWindowTitle();

    glutDisplayFunc(Display);
    glutReshapeFunc(Reshape);
    glutKeyboardFunc(KeyboardDown);
    glutKeyboardUpFunc(KeyboardUp);
    glutMouseFunc(MouseButton);
    glutMotionFunc(MouseLook);
    glutIdleFunc(Idle);

    glutMainLoop();
    return 0;
}
