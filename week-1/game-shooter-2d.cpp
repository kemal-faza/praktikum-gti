#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <algorithm>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <string>
#include <vector>

const int WINDOW_WIDTH = 1000;
const int WINDOW_HEIGHT = 700;

const float WORLD_WIDTH = 100.0f;
const float WORLD_HEIGHT = 100.0f;

struct Bullet
{
    float x;
    float y;
    float speed;
    bool fromPlayer;
    bool active;
};

struct Enemy
{
    float x;
    float y;
    bool alive;
};

float playerX = WORLD_WIDTH * 0.5f;
float playerY = 8.0f;
float playerWidth = 7.0f;
float playerHeight = 3.5f;
float playerSpeed = 48.0f;

std::vector<Enemy> enemies;
std::vector<Bullet> bullets;

bool keyLeft = false;
bool keyRight = false;
bool gameOver = false;
bool victory = false;

float enemyDirection = 1.0f;
float enemySpeed = 8.0f;
float enemyStepDown = 2.2f;
float enemyShootTimer = 0.0f;
float enemyShootInterval = 0.7f;
float shootCooldown = 0.0f;

int score = 0;
int lives = 3;
int level = 1;

int lastTimeMs = 0;

void drawText(float x, float y, const std::string &text, void *font = GLUT_BITMAP_HELVETICA_18)
{
    glRasterPos2f(x, y);
    for (char c : text)
    {
        glutBitmapCharacter(font, c);
    }
}

void drawRect(float x, float y, float w, float h)
{
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

bool overlap(float ax, float ay, float aw, float ah, float bx, float by, float bw, float bh)
{
    return ax < bx + bw && ax + aw > bx && ay < by + bh && ay + ah > by;
}

void createEnemyWave()
{
    enemies.clear();

    const int rows = 5;
    const int cols = 10;
    const float startX = 12.0f;
    const float startY = 80.0f;
    const float spacingX = 7.8f;
    const float spacingY = 6.0f;

    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < cols; ++c)
        {
            Enemy enemy;
            enemy.x = startX + c * spacingX;
            enemy.y = startY - r * spacingY;
            enemy.alive = true;
            enemies.push_back(enemy);
        }
    }

    enemyDirection = 1.0f;
    enemySpeed = 8.0f + level * 1.6f;
    enemyShootInterval = std::max(0.2f, 0.8f - level * 0.08f);
}

void resetGame()
{
    playerX = WORLD_WIDTH * 0.5f;
    bullets.clear();
    score = 0;
    lives = 3;
    level = 1;
    gameOver = false;
    victory = false;
    enemyShootTimer = 0.0f;
    shootCooldown = 0.0f;
    createEnemyWave();
}

void spawnPlayerBullet()
{
    if (shootCooldown > 0.0f || gameOver)
    {
        return;
    }

    Bullet bullet;
    bullet.x = playerX;
    bullet.y = playerY + playerHeight * 0.75f;
    bullet.speed = 75.0f;
    bullet.fromPlayer = true;
    bullet.active = true;
    bullets.push_back(bullet);

    shootCooldown = 0.18f;
}

void spawnEnemyBullet()
{
    if (gameOver)
    {
        return;
    }

    std::vector<int> candidates;
    for (int i = 0; i < static_cast<int>(enemies.size()); ++i)
    {
        if (enemies[i].alive)
        {
            candidates.push_back(i);
        }
    }

    if (candidates.empty())
    {
        return;
    }

    int idx = candidates[std::rand() % candidates.size()];

    Bullet bullet;
    bullet.x = enemies[idx].x + 2.0f;
    bullet.y = enemies[idx].y - 1.8f;
    bullet.speed = -42.0f - level * 3.0f;
    bullet.fromPlayer = false;
    bullet.active = true;
    bullets.push_back(bullet);
}

void updateEnemies(float dt)
{
    bool hitBoundary = false;

    for (Enemy &enemy : enemies)
    {
        if (!enemy.alive)
        {
            continue;
        }

        enemy.x += enemyDirection * enemySpeed * dt;
        if (enemy.x < 2.0f || enemy.x > 94.0f)
        {
            hitBoundary = true;
        }
    }

    if (hitBoundary)
    {
        enemyDirection *= -1.0f;
        for (Enemy &enemy : enemies)
        {
            if (!enemy.alive)
            {
                continue;
            }
            enemy.y -= enemyStepDown;
            if (enemy.y < playerY + 5.0f)
            {
                gameOver = true;
                victory = false;
            }
        }
    }

    enemyShootTimer += dt;
    if (enemyShootTimer >= enemyShootInterval)
    {
        spawnEnemyBullet();
        enemyShootTimer = 0.0f;
    }
}

void updateBullets(float dt)
{
    for (Bullet &bullet : bullets)
    {
        if (!bullet.active)
        {
            continue;
        }

        bullet.y += bullet.speed * dt;

        if (bullet.y < -5.0f || bullet.y > WORLD_HEIGHT + 5.0f)
        {
            bullet.active = false;
            continue;
        }

        if (bullet.fromPlayer)
        {
            for (Enemy &enemy : enemies)
            {
                if (!enemy.alive)
                {
                    continue;
                }

                if (overlap(bullet.x - 0.35f, bullet.y - 1.0f, 0.7f, 2.0f,
                            enemy.x, enemy.y - 2.0f, 4.0f, 3.5f))
                {
                    enemy.alive = false;
                    bullet.active = false;
                    score += 10;
                    break;
                }
            }
        }
        else
        {
            if (overlap(bullet.x - 0.35f, bullet.y - 1.0f, 0.7f, 2.0f,
                        playerX - playerWidth * 0.5f, playerY - playerHeight * 0.5f, playerWidth, playerHeight))
            {
                bullet.active = false;
                --lives;
                if (lives <= 0)
                {
                    gameOver = true;
                    victory = false;
                }
            }
        }
    }

    bullets.erase(
        std::remove_if(bullets.begin(), bullets.end(), [](const Bullet &b)
                       { return !b.active; }),
        bullets.end());
}

void checkWaveClear()
{
    int aliveCount = 0;
    for (const Enemy &enemy : enemies)
    {
        if (enemy.alive)
        {
            ++aliveCount;
        }
    }

    if (aliveCount == 0)
    {
        ++level;
        if (level > 5)
        {
            gameOver = true;
            victory = true;
            return;
        }
        createEnemyWave();
        bullets.clear();
    }
}

void updateGame(float dt)
{
    if (gameOver)
    {
        return;
    }

    if (shootCooldown > 0.0f)
    {
        shootCooldown -= dt;
    }

    if (keyLeft)
    {
        playerX -= playerSpeed * dt;
    }
    if (keyRight)
    {
        playerX += playerSpeed * dt;
    }

    float minX = 3.5f;
    float maxX = WORLD_WIDTH - 3.5f;
    playerX = std::max(minX, std::min(maxX, playerX));

    updateEnemies(dt);
    updateBullets(dt);
    checkWaveClear();
}

void drawPlayer()
{
    float left = playerX - playerWidth * 0.5f;
    float bottom = playerY - playerHeight * 0.5f;

    glColor3f(0.2f, 0.9f, 1.0f);
    drawRect(left, bottom, playerWidth, playerHeight * 0.5f);

    glBegin(GL_TRIANGLES);
    glColor3f(0.8f, 1.0f, 1.0f);
    glVertex2f(playerX, bottom + playerHeight);
    glVertex2f(left + 1.0f, bottom + playerHeight * 0.5f);
    glVertex2f(left + playerWidth - 1.0f, bottom + playerHeight * 0.5f);
    glEnd();

    glColor3f(1.0f, 0.4f, 0.2f);
    drawRect(playerX - 0.8f, bottom - 1.2f, 1.6f, 1.2f);
}

void drawEnemy(const Enemy &enemy)
{
    if (!enemy.alive)
    {
        return;
    }

    glColor3f(0.95f, 0.3f, 0.45f);
    drawRect(enemy.x, enemy.y - 2.0f, 4.0f, 2.2f);

    glColor3f(1.0f, 0.7f, 0.75f);
    drawRect(enemy.x + 0.6f, enemy.y + 0.2f, 2.8f, 1.3f);

    glColor3f(0.1f, 0.1f, 0.1f);
    drawRect(enemy.x + 1.1f, enemy.y + 0.6f, 0.45f, 0.45f);
    drawRect(enemy.x + 2.45f, enemy.y + 0.6f, 0.45f, 0.45f);
}

void drawBullet(const Bullet &bullet)
{
    if (!bullet.active)
    {
        return;
    }

    if (bullet.fromPlayer)
    {
        glColor3f(1.0f, 1.0f, 0.3f);
    }
    else
    {
        glColor3f(1.0f, 0.35f, 0.15f);
    }
    drawRect(bullet.x - 0.25f, bullet.y - 1.0f, 0.5f, 2.0f);
}

void drawBackground()
{
    glBegin(GL_QUADS);
    glColor3f(0.02f, 0.02f, 0.08f);
    glVertex2f(0.0f, 100.0f);
    glVertex2f(100.0f, 100.0f);

    glColor3f(0.01f, 0.01f, 0.03f);
    glVertex2f(100.0f, 0.0f);
    glVertex2f(0.0f, 0.0f);
    glEnd();

    glPointSize(2.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i < 120; ++i)
    {
        float x = std::fmod(i * 17.0f + 13.0f, 100.0f);
        float y = std::fmod(i * 29.0f + 7.0f, 100.0f);
        float twinkle = 0.5f + 0.5f * std::sin(0.2f * static_cast<float>(i) + 0.002f * glutGet(GLUT_ELAPSED_TIME));
        glColor3f(0.3f + 0.7f * twinkle, 0.3f + 0.7f * twinkle, 1.0f);
        glVertex2f(x, y);
    }
    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawBackground();

    for (const Enemy &enemy : enemies)
    {
        drawEnemy(enemy);
    }

    for (const Bullet &bullet : bullets)
    {
        drawBullet(bullet);
    }

    drawPlayer();

    glColor3f(1.0f, 1.0f, 1.0f);
    std::ostringstream hud;
    hud << "SCORE: " << score << "   LIVES: " << lives << "   LEVEL: " << level;
    drawText(2.0f, 96.0f, hud.str());

    if (!gameOver)
    {
        glColor3f(0.85f, 0.85f, 0.95f);
        drawText(2.0f, 3.0f, "A/D atau <-/-> untuk gerak, SPACE untuk menembak");
    }

    if (gameOver)
    {
        if (victory)
        {
            glColor3f(0.4f, 1.0f, 0.5f);
            drawText(36.0f, 56.0f, "YOU WIN!");
        }
        else
        {
            glColor3f(1.0f, 0.35f, 0.35f);
            drawText(33.0f, 56.0f, "GAME OVER");
        }

        glColor3f(1.0f, 1.0f, 1.0f);
        drawText(24.0f, 50.0f, "Tekan R untuk main lagi, ESC untuk keluar");
    }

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
    gluOrtho2D(0.0, WORLD_WIDTH, 0.0, WORLD_HEIGHT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void timer(int)
{
    int now = glutGet(GLUT_ELAPSED_TIME);
    float dt = (now - lastTimeMs) / 1000.0f;
    if (dt > 0.05f)
    {
        dt = 0.05f;
    }
    lastTimeMs = now;

    updateGame(dt);
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void keyDown(unsigned char key, int, int)
{
    if (key == 'a' || key == 'A')
    {
        keyLeft = true;
    }
    else if (key == 'd' || key == 'D')
    {
        keyRight = true;
    }
    else if (key == ' ')
    {
        spawnPlayerBullet();
    }
    else if (key == 'r' || key == 'R')
    {
        if (gameOver)
        {
            resetGame();
        }
    }
    else if (key == 27)
    {
        std::exit(0);
    }
}

void keyUp(unsigned char key, int, int)
{
    if (key == 'a' || key == 'A')
    {
        keyLeft = false;
    }
    else if (key == 'd' || key == 'D')
    {
        keyRight = false;
    }
}

void specialDown(int key, int, int)
{
    if (key == GLUT_KEY_LEFT)
    {
        keyLeft = true;
    }
    else if (key == GLUT_KEY_RIGHT)
    {
        keyRight = true;
    }
}

void specialUp(int key, int, int)
{
    if (key == GLUT_KEY_LEFT)
    {
        keyLeft = false;
    }
    else if (key == GLUT_KEY_RIGHT)
    {
        keyRight = false;
    }
}

void initialize()
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    resetGame();
    lastTimeMs = glutGet(GLUT_ELAPSED_TIME);
}

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutCreateWindow("2D Classic Space Shooter");

    initialize();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyDown);
    glutKeyboardUpFunc(keyUp);
    glutSpecialFunc(specialDown);
    glutSpecialUpFunc(specialUp);
    glutTimerFunc(16, timer, 0);

    glutMainLoop();
    return 0;
}
