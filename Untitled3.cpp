#include <GL/glut.h>
#include <cstdlib>
#include <ctime>

float barX = 0.0f, barWidth = 0.3f;
float squareX = 0.0f, squareY = 1.0f, squareSize = 0.1f;
float speed = 0.01f;
bool gameOver = false;

void init() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    srand(time(0));
}

void drawSquare(float x, float y, float size) {
    glBegin(GL_QUADS);
    glVertex2f(x - size / 2, y - size / 2);
    glVertex2f(x + size / 2, y - size / 2);
    glVertex2f(x + size / 2, y + size / 2);
    glVertex2f(x - size / 2, y + size / 2);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    if (!gameOver) {
        glColor3f(1.0, 0.0, 0.0);
        drawSquare(squareX, squareY, squareSize);
        squareY -= speed;

        if (squareY - squareSize / 2 <= -0.9 && squareX >= barX - barWidth / 2 && squareX <= barX + barWidth / 2) {
            squareY = 1.0f;
            squareX = (rand() % 200 - 100) / 100.0f;
        } else if (squareY < -1.0f) {
            gameOver = true;
        }
    }

    glColor3f(0.0, 1.0, 0.0);
    drawSquare(barX, -0.9f, barWidth);

    if (gameOver) {
        glColor3f(1.0, 1.0, 1.0);
        glRasterPos2f(-0.2f, 0.0f);
        const char* msg = "Game Over!";
        for (int i = 0; msg[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, msg[i]);
    }

    glFlush();  
}

void specialKeys(int key, int, int) {
    if (key == GLUT_KEY_LEFT && barX - barWidth / 2 > -1.0f) barX -= 0.1f;
    if (key == GLUT_KEY_RIGHT && barX + barWidth / 2 < 1.0f) barX += 0.1f;
    glutPostRedisplay();
}

void timer(int) {
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);  
    glutInitWindowSize(800, 600);
    glutCreateWindow("Catch the Square");
    glutDisplayFunc(display);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(0, timer, 0);
    init();
    glutMainLoop();
    return 0;
}
