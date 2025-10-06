#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include <windows.h>
#include <GL/glut.h>


float angle = 0;


void animator(int a){
    glutPostRedisplay();
    glutTimerFunc(1000/60, animator, 5);

    angle += 0.8;
    if(angle > 360.0) angle -= 360.0;

    //printf("Animator e ashchhe, %d\n", a);
}

void reshape(int w, int h){
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, 1, 2, 50.0);
    glMatrixMode(GL_MODELVIEW);
    
    
    printf("reshape\n");
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    //glTranslatef(x_position+1.0, x_position+1.0, 0.0);
    glTranslated(0, 0, -18);
    glRotatef(angle, 0,1,0);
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

    printf("display calling\n");
}

void init(){
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glEnable(GL_DEPTH_TEST);
    printf("init calling\n");
}

void keyboardListener(unsigned char key, int x,int y){
	switch(key){

		case '1':
			printf("\n1 e chaap dse!\n\n");

            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            gluPerspective(30, 1, 2, 50.0);
            glMatrixMode(GL_MODELVIEW);

			break;
            

		case '0':
			printf("\n0 e chaap dse!\n\n");

            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            gluPerspective(60, 1, 2, 50.0);
            glMatrixMode(GL_MODELVIEW);

			break;
            

		default:
			break;
	}
}



int main(int argc, char **argv){

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

    glutInitWindowPosition(10,10);
    glutInitWindowSize(640,640);

    glutCreateWindow("hello!!");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(1000, animator, 5);
    glutKeyboardFunc(keyboardListener);
    init();

    glutMainLoop();
    return 0;
}