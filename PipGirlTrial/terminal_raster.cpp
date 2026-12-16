/*
* Pip Girl Terminal - Rasterization
* Draws a simple terminal using C++, OpenGL, and GLUT
* Reuses the geometric shapes and display callback-
* concepts from my Pac-Man project.
*/

// Gives access to OpenGL drawing and GLUT window function
#include <GLUT/glut.h>

// Draws a rectangle using four vertices
// x1/y1 are bottom-left corner
// x2/y2 are the top-right corner
// r/g/b color values
void rectangle(float x1, float y1, float x2, float y2, float r, float g, float b){
    glColor3f(r, g, b); // red, green, blue

    glBegin(GL_QUADS); // forms a quadrilateral
        glVertex2f(x1, y1);
        glVertex2f(x2, y1); // bottom-right
        glVertex2f(x2, y2);
        glVertex2f(x1, y2); // top-left
    glEnd(); // ends shape
}

// Draws text using GLUT's built-in bitmap font
void drawText(float x, float y, const char* message) {
    glRasterPos2f(x, y); // sets starting position of text

    while (*message) {
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, *message); // draws just like line 26 says
        message++; // moving to next character
    }
}

// Draws everything in the terminal window
void display(){
    glClear(GL_COLOR_BUFFER_BIT); // clears previous frame

    // Dark background
    rectangle(0, 0, 600, 450, 0.06f, 0.08f, 0.08f);

    // Gray terminal outer body
    rectangle(100, 50, 500, 400, 0.25f, 0.28f, 0.27f);

    // Black screen border
    rectangle(130, 145, 470, 370, 0.03f, 0.05f, 0.04f);

    // Green screen display
    rectangle(145, 160, 455, 355, 0.02f, 0.14f, 0.06f);

    // Screen text
    glColor3f(0.3f, 1.0f, 0.4f); // bright green
    drawText(170, 315, "PIP GIRL TERMINAL"); // title
    drawText(170, 275, "STATUS: ONLINE"); // system status
    drawText(170, 235, "SYSTEM READY"); // system message
    drawText(170, 195, "HP: 100"); // hp health value

    // Three buttons drawn
    for (int i = 0; i < 3; i++) {
        float x = 190 + i * 90; // calculates button's horizontal position
        rectangle(x, 85, x + 50, 115, 0.55f, 0.58f, 0.55f); // gray button drawn
    }

    glutSwapBuffers(); // displays finished frame using double buffering
}

// Set up the 2D coordinate system
void reshape(int width, int height) {
    glViewport(0, 0, width, height); // area OpenGL can draw into

    glMatrixMode(GL_PROJECTION); // selects projection matrix
    glLoadIdentity();
    gluOrtho2D(0, 600, 0, 450); // Sets 2D coordinate system from 0-600 and 0-450

    glMatrixMode(GL_MODELVIEW); // selects model-view matrix
    glLoadIdentity(); // resets model view matrix
}

int main(int argc, char** argv) { // program running here
    glutInit(&argc, argv); //initializes GLUT
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB); // Uses RBG color and double buffering
    glutInitWindowSize(600, 450); // sets intial window dimensions
    glutCreateWindow("Pip Girl Rasterization"); // Creates OpenGL window

    glutDisplayFunc(display); // draws scene
    glutReshapeFunc(reshape); // reshapes dimensions if needed

    glutMainLoop(); // end of loop
    return 0; // returns success
}