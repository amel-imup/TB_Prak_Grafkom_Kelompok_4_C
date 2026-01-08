#include <GL/glut.h>
#include <stdlib.h>

int screenWidth = 1920;
int screenHeight = 1080;

// Camera position
float camX = 0.0f;
float camY = 15.0f;
float camZ = 25.0f;

// Look at point (center/target)
float lookX = 0.0f;
float lookY = 0.0f;
float lookZ = 0.0f;

// Movement speed
float moveSpeed = 0.2f;
float zoomSpeed = 0.5f;

int colorR = 255;
int colorG = 255;
int colorB = 255;

int gap = 1;

void grid3D();


void drawObject3D() {

    glColor3ub(colorR, colorG, colorB);
    glPushMatrix();
    grid3D();
    glPopMatrix();
    
}

void grid3D()
{
    glLineWidth(1.0);
    glBegin(GL_LINES)
    for (int i = -50; i <= 50; i += gap)
    {
        glVrtex3f(-50.0, 0.0, i)
        glVertex3f(50.0, 0.0, i);

        glvertex3f(i, 0.0, -50.0);
        glVertex3f(i, 0.0, 50.0);
    }
    glEnd();
}


void changeColor() {
    colorR = (colorR + 50) % 256;
    colorG = (colorG + 30) % 256;
    colorB = (colorB + 80) % 256;
}

void display() {
    glClear(GL_COLOUR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glloadIdentity();
    gluLookAt(camX, camY, camZ, lookX, lookY, lookZ, 0.0f, 1.0f, 0.0f)
    drawObject3D();
    glFlush()
    glutSwapBuffers();
}

void keyboard(unsigned char char, int x, int y) {
    switch(key) {
        case 27:  // ESC key - Exit
            exit(0);
            break;
        case '+':
        case '=':  
            camZ -= zoomSpeed;
            break;       
        case '-':
        case '_': 
            camZ += zoomSpeed;
            break;
        case 'p':
            gap += 1;
            break;
        case 'o':
            if (gap > 1) gap -= 1;
            break;
        case 'c':
            changeColor();
            break;
    }
    glutPostRedisplay();
}

// Special keys untuk arrow keys
void specialKeys(int key, int x, int y) {
    switch(key) {
        case GLUT_KEY_UP:     
            camY += moveSpeed;
            break;
            
        case GLUT_KEY_DOWN:  
            camY -= moveSpeed;
            break;
            
        case GLUT_KEY_LEFT:  
            camX -= moveSpeed;
            break;
            
        case GLUT_KEY_RIGHT: 
            camX += moveSpeed;
            break;
    }
    glutPostRedisplay();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    gluPerspective(45.0, (double)w / (double)h, 1.0, 100.0);
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    screenWidth = w;
    screenHeight = h;
}

void init() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glColor3f(1.0, 1.0, 1.0);
    glEnable(GL_DEPTH_TEST);
}

int main() {
    glutInit(&argc, argv);
    glutInitDisplayMode(GL_DOUBLE | GL_RGB | GL_DEPTH);
    
    glutInitWindowSize(screenWidth, screenHeight);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Code 09");
    glutFullScreen();
    init();
    
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);  // Register special keys (arrow keys)
    glutMainLoop();
    return 0;
}
