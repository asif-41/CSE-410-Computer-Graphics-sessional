#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include <windows.h>
#include <GL/glut.h>


float x_position = -10.0;
int dir = 1;


void animator(int a){
    glutPostRedisplay();
    glutTimerFunc(1000/60, animator, 5);

    if(x_position+0.1 > 8.0 && dir == 1){
        dir = -1;
    }
    else if(x_position-0.1 < -10.0 && dir == -1){
        dir = 1;
    }
    x_position += dir * 0.1;

    //printf("Animator e ashchhe, %d\n", a);
}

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

    glTranslatef(x_position+1.0, x_position+1.0, 0.0);
    glBegin(GL_QUADS);

    glColor3f(1.0, 0.0, 0.0);
    glVertex2d(-1.0, 1.0);
    glVertex2d(1.0, 1.0);
    
    glColor3f(0.0, 1.0, 0.0);
    glVertex2d(1.0, -1.0);
    glVertex2d(-1.0, -1.0);

    glEnd();


    glutSwapBuffers();

    printf("display calling\n");
}

void init(){
    glClearColor(0.0, 0.0, 0.0, 0.0);
    printf("init calling\n");
}



int main(int argc, char **argv){

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);

    glutInitWindowPosition(10,10);
    glutInitWindowSize(640,640);

    glutCreateWindow("hello!!");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(1000, animator, 5);
    init();

    glutMainLoop();
    return 0;
}