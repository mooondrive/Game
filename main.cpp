//Faharia Lami       id:41220300337
//Ankon Mondal MOon  id:41220300282


#include <GL/glut.h>
#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <time.h>

// Player B smooth movement
float targetX = 20, targetY = 20;
float moveSpeed = 5.0f;  // speed of square movement

// Square (Player B)
float sx1 = 20, sy1 = 20;
float sx2 = 20, sy2 = 0;
float sx3 = 0,  sy3 = 0;
float sx4 = 0,  sy4 = 20;

// Triangle (Player A)
float tx = 250, ty = 250; // position (center)

// Movement step
float deltaX = 20.0f;
float deltaY = 20.0f;

// Timing
clock_t startTime;
clock_t lastTeleportTime = 0;
float cooldown = 0.5f;  // seconds
float gameDuration = 20.0f; // 20 sec survival time
bool gameOver = false;
char winnerMsg[50] = "";

// Helper: check collision between triangle & square
bool checkCollision() {
    // Square bounding box
    float minX = fmin(fmin(sx1, sx2), fmin(sx3, sx4));
    float maxX = fmax(fmax(sx1, sx2), fmax(sx3, sx4));
    float minY = fmin(fmin(sy1, sy2), fmin(sy3, sy4));
    float maxY = fmax(fmax(sy1, sy2), fmax(sy3, sy4));

    // Triangle (approx as circle around it)
    float radius = 15;
    if (tx + radius > minX && tx - radius < maxX &&
        ty + radius > minY && ty - radius < maxY) {
        return true;
    }
    return false;
}

void drawText(float x, float y, char *string) {
    glRasterPos2f(x, y);
    for (char *c = string; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Draw Player B (square)
    glColor3f(0.5f, 0.0f, 0.5f);
    glBegin(GL_POLYGON);
        glVertex2f(sx1, sy1);
        glVertex2f(sx2, sy2);
        glVertex2f(sx3, sy3);
        glVertex2f(sx4, sy4);
    glEnd();

    // Draw Player A (triangle)
    glColor3f(1.0f, 0.5f, 0.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(tx, ty + 15);
        glVertex2f(tx - 15, ty - 15);
        glVertex2f(tx + 15, ty - 15);
    glEnd();

    // Check game end
    if (!gameOver) {
        clock_t now = clock();
        float elapsed = (float)(now - startTime) / CLOCKS_PER_SEC;
        if (checkCollision()) {
            sprintf(winnerMsg, "Player A Wins!");
            gameOver = true;
        } else if (elapsed >= gameDuration) {
            sprintf(winnerMsg, "Player B Wins!");
            gameOver = true;
        }
    }

    // Draw winner message
    if (gameOver) {
        glColor3f(1.0, 1.0, 1.0);
        drawText(200, 250, winnerMsg);
        drawText(180, 220, "Press R to restart");
    }

    glutSwapBuffers();
}

void customization() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);
    glMatrixMode(GL_MODELVIEW);
}

void keyboardfunc(unsigned char key, int x, int y) {
    if (gameOver && key == 'r') {
        // Restart game
        tx = 250; ty = 250;
        sx1 = 20; sy1 = 20;
        sx2 = 20; sy2 = 0;
        sx3 = 0;  sy3 = 0;
        sx4 = 0;  sy4 = 20;
        startTime = clock();
        gameOver = false;
        sprintf(winnerMsg, "");
    }

    if (gameOver) return;

    switch (key) {
        case 'w': ty += deltaY; break;
        case 's': ty -= deltaY; break;
        case 'a': tx -= deltaX; break;
        case 'd': tx += deltaX; break;
    }
    glutPostRedisplay();
}

void onMouseClick(int button, int state, int x, int y) {
    if (gameOver) return;

    if (button == GLUT_LEFT_BUTTON && state == GLUT_UP) {
        clock_t now = clock();
        float elapsed = (float)(now - lastTeleportTime) / CLOCKS_PER_SEC;
        if (elapsed >= cooldown) {
            int oglY = 500 - y;   // Convert to OpenGL coords
            float halfSize = 10.0f;

            sx1 = x + halfSize; sy1 = oglY + halfSize;
            sx2 = x + halfSize; sy2 = oglY - halfSize;
            sx3 = x - halfSize; sy3 = oglY - halfSize;
            sx4 = x - halfSize; sy4 = oglY + halfSize;

            lastTeleportTime = now;
        }
        glutPostRedisplay();
    }
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
    glutInitWindowPosition(100, 50);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Two Player Game: Triangle vs Square");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboardfunc);
    glutMouseFunc(onMouseClick);

    customization();
    startTime = clock();
    glutMainLoop();
    return 0;
}
