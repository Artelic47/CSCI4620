/*
* Pip Girl Terminal - Rasterization
* Draws a simple terminal using C++, OpenGL, and GLUT
* Reuses the geometric shapes and display callback-
* concepts from my Pac-Man project. 
*/

#include <GLUT/glut.h>

// Draws a rectangle using four vertices
void rectangle(float x1, float y1, float x2, float y2, float r, float g, float b){
    glColor3f(r, g, b);

    glBegin(GL_QUADS);
        glVertex2f(x1, y1);
        glVertex2f(x2, y1);
        glVertex2f(x2, y2);
        glVertex2f(x1, y2);
    glEnd();
}

// Draws text using GLUT's built-in bitmap font
void drawText(float x, float y, const char* message) {
    glRasterPos2f(x, y);

    while (*message) {
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, *message);
        message++;
    }
}

// Draws the terminal
void display(){
    glClear(GL_COLOR_BUFFER_BIT);

    // Dark background
    rectangle(0, 0, 600, 450, 0.06f, 0.08f, 0.08f);

    // Gray terminal body
    rectangle(100, 50, 500, 400, 0.25f, 0.28f, 0.27f);

    // Black screen border
    rectangle(130, 145, 470, 370, 0.03f, 0.05f, 0.04f);

    // Green screen
    rectangle(145, 160, 455, 355, 0.02f, 0.14f, 0.06f);

    // Screen text
    glColor3f(0.3f, 1.0f, 0.4f);
    drawText(170, 315, "PIP GIRL TERMINAL");
    drawText(170, 275, "STATUS: ONLINE");
    drawText(170, 235, "SYSTEM READY");
    drawText(170, 195, "HP: 100");

    // Three buttons
    for (int i = 0; i < 3; i++) {
        float x = 190 + i * 90;
        rectangle(x, 85, x + 50, 115, 0.55f, 0.58f, 0.55f);
    }

    glutSwapBuffers();
}

// Set up the 2D coordinate system
void reshape(int width, int height) {
    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 600, 0, 450);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 450);
    glutCreateWindow("Pip Girl Rasterization");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutMainLoop();
    return 0;
}