#include <GL/glut.h>  // Include OpenGL Utility Toolkit (GLUT) for windowing and input handling
#include <cstdlib>    // For random number generation (rand() and srand())
#include <ctime>      // For seeding the random number generator (time())

// Global variables to track game state
float barX = 0.0f;          // X position of the player-controlled bar
float barWidth = 0.3f;      // Width of the bar
float squareX = 0.0f;       // X position of the falling square
float squareY = 1.0f;       // Y position of the falling square
float squareSize = 0.1f;    // Size of the square
float speed = 0.01f;        // Speed at which the square falls
bool gameOver = false;      // Flag to indicate if the game is over

/**
 * @brief Initializes OpenGL settings and seeds the random number generator.
 */
void init() {
    glClearColor(0.0, 0.0, 0.0, 1.0);  // Set the background color to black (R=0, G=0, B=0, Alpha=1)
    srand(time(0));                   // Seed the random number generator for randomness
}

/**
 * @brief Draws a square at the specified position with the given size.
 * 
 * @param x The X coordinate of the square's center.
 * @param y The Y coordinate of the square's center.
 * @param size The size of the square (width and height).
 */
void drawSquare(float x, float y, float size) {
    glBegin(GL_QUADS);  // Begin drawing a quadrilateral (square)
    glVertex2f(x - size / 2, y - size / 2);  // Bottom-left corner
    glVertex2f(x + size / 2, y - size / 2);  // Bottom-right corner
    glVertex2f(x + size / 2, y + size / 2);  // Top-right corner
    glVertex2f(x - size / 2, y + size / 2);  // Top-left corner
    glEnd();  // End drawing
}

/**
 * @brief Main display function that renders the game objects and updates the game state.
 */
void display() {
    glClear(GL_COLOR_BUFFER_BIT);  // Clear the screen with the background color

    if (!gameOver) {
        // Draw the falling square in red
        glColor3f(1.0, 0.0, 0.0);  // Set color to red (R=1, G=0, B=0)
        drawSquare(squareX, squareY, squareSize);

        // Update the square's position (move it downward)
        squareY -= speed;

        // Check for collision between the square and the bar
        if (squareY - squareSize / 2 <= -0.9 && squareX >= barX - barWidth / 2 && squareX <= barX + barWidth / 2) {
            // Reset the square to the top with a new random X position
            squareY = 1.0f;  // Move the square back to the top of the screen
            squareX = (rand() % 200 - 100) / 100.0f;  // Random X position between -1.0 and 1.0
        } else if (squareY < -1.0f) {
            // If the square misses the bar, end the game
            gameOver = true;
        }
    }

    // Draw the player-controlled bar in green
    glColor3f(0.0, 1.0, 0.0);  // Set color to green (R=0, G=1, B=0)
    drawSquare(barX, -0.9f, barWidth);

    // Display "Game Over" message if the game has ended
    if (gameOver) {
        glColor3f(1.0, 1.0, 1.0);  // Set color to white (R=1, G=1, B=1)
        glRasterPos2f(-0.2f, 0.0f);  // Set text position
        const char* msg = "Game Over!";  // Game over message
        for (int i = 0; msg[i]; i++) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, msg[i]);  // Render each character
        }
    }

    glFlush();  // Render immediately (no buffer swapping in single-buffered mode)
}

/**
 * @brief Handles special key presses (e.g., arrow keys) to move the bar.
 * 
 * @param key The key that was pressed (e.g., GLUT_KEY_LEFT, GLUT_KEY_RIGHT).
 * @param x The X coordinate of the mouse (not used here).
 * @param y The Y coordinate of the mouse (not used here).
 */
void specialKeys(int key, int x, int y) {
    // Move the bar left or right within the screen bounds
    if (key == GLUT_KEY_LEFT && barX - barWidth / 2 > -1.0f) {
        barX -= 0.1f;  // Move bar left by 0.1 units
    }
    if (key == GLUT_KEY_RIGHT && barX + barWidth / 2 < 1.0f) {
        barX += 0.1f;  // Move bar right by 0.1 units
    }
    glutPostRedisplay();  // Request a redraw to reflect the changes
}

/**
 * @brief Timer function to update the game at regular intervals.
 * 
 * @param value A user-defined value (not used here).
 */
void timer(int value) {
    glutPostRedisplay();  // Request a redraw to update the game state
    glutTimerFunc(16, timer, 0);  // Call this function again after ~16ms (~60 FPS)
}

/**
 * @brief Main function to initialize and start the game.
 * 
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line arguments.
 * @return int Exit status of the program.
 */
int main(int argc, char** argv) {
    glutInit(&argc, argv);  // Initialize GLUT
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);  // Use single buffering and RGB color mode
    glutInitWindowSize(800, 600);  // Set the initial window size
    glutCreateWindow("Catch the Square");  // Create the game window with a title
    glutDisplayFunc(display);  // Set the display callback function
    glutSpecialFunc(specialKeys);  // Set the special key callback function
    glutTimerFunc(0, timer, 0);  // Start the timer for animation
    init();  // Initialize OpenGL settings
    glutMainLoop();  // Enter the GLUT event processing loop
    return 0;  // Exit the program
}