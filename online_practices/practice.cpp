#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <windows.h>
#include <GL/glut.h>


double angle = 0;
double angleDiff = 1.0;


void keyboardListener(unsigned char key, int x, int y){
    printf("Keyboard press: %u\n\n", key);
}

void animator(int x){

    angle += angleDiff;
    if(angle > 360.0) angle -= 360;

    glutPostRedisplay();
    glutTimerFunc(1000/60, animator, 5);
}

void display(){
    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glTranslated(0, 0, 0);
    glRotated(angle, 0, 0, 1);

    glBegin(GL_QUADS);

    //front
    glColor3f(1.0,0.0,0.0);
    glVertex3f(-1.0,1.0,1.0);
    glVertex3f(-1.0,-1.0,1.0);
    glVertex3f(1.0,-1.0,1.0);
    glVertex3f(1.0,1.0,1.0);
    //back
    glColor3f(0.0,1.0,0.0);
    glVertex3f(1.0,1.0,-1.0);
    glVertex3f(1.0,-1.0,-1.0);
    glVertex3f(-1.0,-1.0,-1.0);
    glVertex3f(-1.0,1.0,-1.0);
    //right
    glColor3f(0.0,0.0,1.0);
    glVertex3f(1.0,1.0,1.0);
    glVertex3f(1.0,-1.0,1.0);
    glVertex3f(1.0,-1.0,-1.0);
    glVertex3f(1.0,1.0,-1.0);
    //left
    glColor3f(1.0,1.0,0.0);
    glVertex3f(-1.0,1.0,-1.0);
    glVertex3f(-1.0,-1.0,-1.0);
    glVertex3f(-1.0,-1.0,1.0);
    glVertex3f(-1.0,1.0,1.0);
    //top
    glColor3f(0.0,1.0,1.0);
    glVertex3f(-1.0,1.0,-1.0);
    glVertex3f(-1.0,1.0,1.0);
    glVertex3f(1.0,1.0,1.0);
    glVertex3f(1.0,1.0,-1.0);
    //bottom
    glColor3f(1.0,0.0,1.0);
    glVertex3f(-1.0,-1.0,-1.0);
    glVertex3f(-1.0,-1.0,1.0);
    glVertex3f(1.0,-1.0,1.0);
    glVertex3f(1.0,-1.0,-1.0);

    glEnd();

    glutSwapBuffers();
    printf("Display done!\n");
}

void resize(int w, int h){
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, 1, 2, 50);
    
    gluLookAt(0,10,-5,   0, 0, 0,    0,1,0);
    glMatrixMode(GL_MODELVIEW);

    printf("Reshaping: %d %d\n", w, h);
}

void init(){
    printf("Initiating display\n");
    glClearColor(0, 0, 0, 0);
    glEnable(GL_DEPTH_TEST);
}

int main(int argc, char **argv){

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(640, 480);
    glutInitWindowPosition(10, 10);

    glutCreateWindow("Practice!");

    glutDisplayFunc(display);
    glutReshapeFunc(resize);
    glutTimerFunc(1000, animator, 5);
    glutKeyboardFunc(keyboardListener);

    init();
    
    printf("All okay!\n");
    glutMainLoop();

    return 0;
}
