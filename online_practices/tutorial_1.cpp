#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include <windows.h>
#include <GL/glut.h>

void reshape(int w, int h){
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-10, 10, -10, 10);
    glMatrixMode(GL_MODELVIEW);
    
    
    printf("reshape\n");
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();


    glBegin(GL_QUADS);

    glVertex2d(5,5);
    glVertex2d(5,-5);
    glVertex2d(-5,5);
    glVertex2d(-5,10);

    glEnd();


    glFlush();

    printf("display calling\n");
}

void init(){
    glClearColor(0.0, 0.0, 0.0, 0.0);
    printf("init calling\n");
}



int main(int argc, char **argv){

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB);

    glutInitWindowPosition(10,10);
    glutInitWindowSize(640,480);

    glutCreateWindow("hello!!");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    init();

    glutMainLoop();
    return 0;
}