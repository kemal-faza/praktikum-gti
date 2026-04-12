#include <GL/glut.h>
#include <cmath>
#include <vector>

// Definisikan PI secara manual untuk menghindari masalah kompatibilitas compiler
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Parameter Global (Bisa kamu manipulasi)
long long int resolusi = 2900; // Nilai 'n': semakin tinggi, bola semakin mulus
float radius = 50.0f;          // Ukuran bola

// Arsitektur Data Dinamis (Menggantikan object3D_t statis)
struct Point3D
{
    float x, y, z;
};

std::vector<Point3D> vertices;
std::vector<int> indices;

// 1. Fase Kalkulasi (Hanya dipanggil SATU KALI)
void generateSphere(int n, float r)
{
    vertices.clear();
    indices.clear();

    // Kalkulasi jarak sudut (Step) per iterasi
    float yawStep = (2.0f * M_PI) / n;
    float pitchStep = M_PI / n;

    // Kalkulasi Titik Koordinat (Vertices)
    for (int i = 0; i <= n; ++i)
    {
        float pitch = M_PI / 2.0f - i * pitchStep; // Bergerak dari kutub utara ke selatan
        float y = r * sin(pitch);
        float xz = r * cos(pitch);

        for (int j = 0; j <= n; ++j)
        {
            float yaw = j * yawStep;
            float x = xz * cos(yaw);
            float z = xz * sin(yaw);
            vertices.push_back({x, y, z});
        }
    }

    // Kalkulasi Hubungan Antar Titik (Faces/Indices)
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            int p0 = i * (n + 1) + j;
            int p1 = p0 + 1;
            int p2 = (i + 1) * (n + 1) + j;
            int p3 = p2 + 1;

            // Menyusun poligon segiempat (Quad)
            indices.push_back(p0);
            indices.push_back(p2);
            indices.push_back(p3);
            indices.push_back(p1);
        }
    }
}

// 2. Fase Rendering (Dipanggil 60 kali per detik)
void display()
{
    // Bersihkan layar dan buffer kedalaman
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Matriks Translasi: Mundurkan kamera agar bola terlihat di layar
    glTranslatef(0.0f, 0.0f, -150.0f);

    // Matriks Rotasi: Putar bola secara terus-menerus
    static float angle = 0.0f;
    glRotatef(angle, 1.0f, 1.0f, 0.0f);
    angle += 0.5f; // Kecepatan putar

    // Render bola dalam bentuk Wireframe (Kerangka Garis)
    glColor3f(0.0f, 1.0f, 0.0f); // Warna hijau

    for (size_t i = 0; i < indices.size(); i += 4)
    {
        glBegin(GL_LINE_LOOP);
        for (int k = 0; k < 4; ++k)
        {
            Point3D v = vertices[indices[i + k]];
            glVertex3f(v.x, v.y, v.z);
        }
        glEnd();
    }

    // Tukar buffer memori ke layar
    glutSwapBuffers();
}

// Pengatur Framerate (Looping Engine)
void timer(int value)
{
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // 16 milidetik = ~60 FPS
}

// Pengatur Perspektif Kamera (View Matrix)
void reshape(int w, int h)
{
    if (h == 0)
        h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w / (float)h, 1.0f, 500.0f);
    glMatrixMode(GL_MODELVIEW);
}

// Fungsi Utama
int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Sphere Renderer - Resolusi Dinamis");

    glEnable(GL_DEPTH_TEST); // Aktifkan kalkulasi kedalaman Z

    // BANGUN GEOMETRI DI SINI (Bukan di dalam loop rendering)
    generateSphere(resolusi, radius);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);

    glutMainLoop(); // Mulai siklus grafis
    return 0;
}