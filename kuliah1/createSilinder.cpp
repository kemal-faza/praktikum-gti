#include <GL/glut.h>
#include <cmath>
#include <vector>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// 1. Arsitektur Data Memori
struct Point3D
{
    float x, y, z;
};
std::vector<Point3D> vertices;
std::vector<int> indices;

// Parameter Geometri Botol
int resolusi = 20;

// Pipa silinder
// std::vector<float> r = {60.0f, 60.0f, 60.0f, 60.0f};
// std::vector<float> h = {40.0f, 40.0f, 40.0f};

// Botol
// std::vector<float> r = {50.0f, 60.0f, 60.0f, 20.0f, 20.0f};
// std::vector<float> h = {10.0f, 70.0f, 50.0f, 30.0f};

// Botol 2
// std::vector<float> r = {40.0f, 50.0f, 50.0f, 45.0f, 50.0f, 50.0f, 20.0f, 20.0f, 17.0f, 20.0f, 20.0f, 17.0f};
// std::vector<float> h = {5.0f, 60.0f, 5.0f, 5.0f, 70.0f, 50.0f, 40.0f, 40.0f, 4.0f, 10.0f, 4.0f};

// Gelas
// std::vector<float> r = {40.0f, 50.0f, 70.0f, 70.0f, 68.0f};
// std::vector<float> h = {5.0f, 70.0f, 100.0f, 5.0f};

// Lampion
std::vector<float> r = {30.0f, 40.0f, 50.0f, 60.0f, 70.0f, 70.0f, 60.0f, 50.0f, 40.0f, 30.0f};
std::vector<float> h = {10.0f, 12.0f, 14.0f, 25.0f, 80.0f, 25.0f, 14.0f, 12.0f, 10.0f};

// 2. Fungsi Pembangun Geometri (Dieksekusi sekali di CPU)
void generateStackedCylinder(int n, const std::vector<float> &r, const std::vector<float> &h)
{
    vertices.clear();
    indices.clear();

    int m = h.size();
    std::vector<float> y_pos(m + 1, 0.0f);

    // Akumulasi sumbu Y agar titik 0 ada di tengah botol (memudahkan rotasi kamera)
    float totalHeight = 0;
    for (float height : h)
        totalHeight += height;
    y_pos[0] = -totalHeight / 2.0f; // Offset ke bawah

    for (int i = 0; i < m; ++i)
    {
        y_pos[i + 1] = y_pos[i] + h[i];
    }

    float thetaStep = (2.0f * M_PI) / n;
    for (int i = 0; i <= m; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            float theta = j * thetaStep;
            float x = r[i] * cos(theta);
            float z = r[i] * sin(theta);
            vertices.push_back({x, y_pos[i], z});
        }
    }

    int bottomCenterIdx = vertices.size();
    vertices.push_back({0.0f, y_pos[0], 0.0f});

    int topCenterIdx = vertices.size();
    vertices.push_back({0.0f, y_pos[m], 0.0f});

    for (int i = 0; i < m; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            int p0 = i * n + j;
            int p1 = i * n + ((j + 1) % n);
            int p2 = (i + 1) * n + ((j + 1) % n);
            int p3 = (i + 1) * n + j;

            indices.push_back(p0);
            indices.push_back(p1);
            indices.push_back(p2);
            indices.push_back(p0);
            indices.push_back(p2);
            indices.push_back(p3);
        }
    }

    for (int j = 0; j < n; ++j)
    {
        indices.push_back(bottomCenterIdx);
        indices.push_back((j + 1) % n);
        indices.push_back(j);
    }

    int topRingStart = m * n;
    for (int j = 0; j < n; ++j)
    {
        indices.push_back(topCenterIdx);
        indices.push_back(topRingStart + j);
        indices.push_back(topRingStart + ((j + 1) % n));
    }
}

// 3. Pipeline Rendering (Dieksekusi 60x per detik oleh GPU)
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Menarik kamera ke belakang dan sedikit ke atas agar botol terlihat utuh
    gluLookAt(0.0, 100.0, 350.0, // Posisi Mata (Eye)
              0.0, 0.0, 0.0,     // Titik Target (Center)
              0.0, 1.0, 0.0);    // Vektor Atas (Up)

    // Rotasi global
    static float angle = 0.0f;
    glRotatef(angle, 0.0f, 1.0f, 0.0f); // Putar di sumbu Y
    angle += 0.5f;

    // Memaksa OpenGL menggambar hanya garis tepi (Wireframe)
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glColor3f(1.0f, 0.0f, 0.0f); // Warna garis merah

    glBegin(GL_TRIANGLES);
    for (size_t i = 0; i < indices.size(); ++i)
    {
        int idx = indices[i];
        glVertex3f(vertices[idx].x, vertices[idx].y, vertices[idx].z);
    }
    glEnd();

    glutSwapBuffers();
}

// 4. Manajemen Frame Rate
void timer(int value)
{
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

// 5. Transformasi Proyeksi Layar
void reshape(int w, int h)
{
    if (h == 0)
        h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w / (float)h, 1.0f, 1000.0f);
    glMatrixMode(GL_MODELVIEW);
}

// 6. Titik Masuk (Entry Point)
int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Topologi Botol 3D - Wireframe");

    glEnable(GL_DEPTH_TEST);

    // Inisialisasi geometri SATU KALI sebelum loop dimulai
    generateStackedCylinder(resolusi, r, h);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}