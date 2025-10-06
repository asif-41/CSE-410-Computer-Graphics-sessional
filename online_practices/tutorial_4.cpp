#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include <windows.h>
#include <GL/glut.h>


float x_position = -25.0;
int dir = 1;


void animator(int a){
    glutPostRedisplay();
    glutTimerFunc(1000/60, animator, 5);

    // if(x_position+0.1 > -5.0 && dir == 1){
    //     dir = -1;
    // }
    // else if(x_position-0.1 < -45.0 && dir == -1){
    //     dir = 1;
    // }
    // x_position += dir * 1;

    //printf("Animator e ashchhe, %d\n", a);
}

void reshape(int w, int h){
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, 1, 2, 1000.0);

    gluLookAt(50,50,50,	0,50,0,	0,0,1);
    glMatrixMode(GL_MODELVIEW);
    
    
    printf("reshape\n");
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    //glTranslatef(x_position+1.0, x_position+1.0, 0.0);
    glTranslated(0, 0, x_position);
    glBegin(GL_POLYGON);

    glColor3f(1.0, 0.0, 0.0);
    glVertex3d(-20, 20, 0);
    glVertex3d(-20, -20, 0);
    glVertex3d(20, -20, 0);
    glVertex3d(20, 20, 0);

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