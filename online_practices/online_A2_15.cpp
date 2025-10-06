#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <windows.h>
#include <GL/glut.h>

#include "myFunc/openGL_custom_func.h"
#include "myFunc/openGL_custom_func.cpp"

#define pi (2*acos(-0.0))
#define EPS 1e-8

bool drawGrid = false;
bool drawAxes = false;
bool draw3dGrid = false;

double step = 1.0;
double angleStep = 2.5;

double angStep = 0;
double omega = 10;
point center(0,0,0);
double rad = 20;
point dropAxis(0,0,-1);
double dropAngle = 10;
double dropHeight = 50;
double seatWidth = 10;





//  TASK 1
point cameraLoc = point(100, 100, 50);
// point cameraLoc = point(100, 100, 100);
point cameraUp = point(-1.0/sqrt(3), -1.0/sqrt(3), -1.0/sqrt(3)+3);
point cameraLook = point(-1.0/sqrt(3), -1.0/sqrt(3), -1.0/sqrt(3));
// point cameraRight = point(-1.0/sqrt(2), 1.0/sqrt(2), 0);
// point cameraLoc = point(0, 0, 250);
// point cameraUp = point(0, 1, 0);
// point cameraLook = point(0, 0, -1);
// point cameraRight = point(1, 0, 0);


void keyboardListener(unsigned char key, int x, int y);
void specialKeyListener(int key, int x, int y);
void mouseListener(int button, int state, int x, int y);

void display();
void animate();
void init();




int main(int argc, char **argv){
    glutInit(&argc, argv);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(0, 0);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    
    glutCreateWindow("Hello");

    glutKeyboardFunc(keyboardListener);
    glutSpecialFunc(specialKeyListener);
    glutMouseFunc(mouseListener);
    glutDisplayFunc(display);
    glutIdleFunc(animate);
    init();

    glutMainLoop();
    return 0;
}


void keyboardListener(unsigned char key, int x, int y){
    point cameraRight = crossUnit(cameraLook, cameraUp);
    point prevCameraLook = cameraLook;
    point prevCameraUp = prevCameraUp;

    //double l;
    point temp, temp1, temp2;

    switch(key){
        case 'x':
            drawAxes==true ? drawAxes=false : drawAxes=true;
            break;
        case 'g':
            drawGrid==true ? drawGrid=false : drawGrid=true;
            break;
        case 'G':
            draw3dGrid==true ? draw3dGrid=false : draw3dGrid=true;
            break;
        case 'l':
            cameraLook = -cameraLook;
            break;


        case '1':
            cameraLook = rotateVec(angleStep, cameraLook, -cameraRight);
            break;
        case '2':
            cameraLook = rotateVec(-angleStep, cameraLook, -cameraRight);
            break;
        case '3':
            cameraLook = rotateVec(angleStep, cameraLook, cameraUp);
            cameraUp = rotateVec(angleStep, cameraUp, -prevCameraLook);
            break;
        case '4':
            cameraLook = rotateVec(-angleStep, cameraLook, cameraUp);
            cameraUp = rotateVec(-angleStep, cameraUp, -prevCameraLook);
            break;
        case '5':
            cameraUp = rotateVec(-angleStep, cameraUp, -cameraRight);
            break;
        case '6':
            cameraUp = rotateVec(+angleStep, cameraUp, -cameraRight);
            break;
        case '7':
            cameraLook = rotateVec(angleStep, cameraLook, cameraUp);
            cameraUp = rotateVec(angleStep, cameraUp, -prevCameraLook);
            cameraLook = rotateVec(angleStep, cameraLook, -cameraRight);
            break;
        case '8':
            cameraLook = rotateVec(angleStep, cameraLook, cameraUp);
            cameraUp = rotateVec(angleStep, cameraUp, -prevCameraLook);
            cameraLook = rotateVec(-angleStep, cameraLook, -cameraRight);
            break;
        case '9':
            cameraLook = rotateVec(-angleStep, cameraLook, cameraUp);
            cameraUp = rotateVec(-angleStep, cameraUp, -prevCameraLook);
            cameraLook = rotateVec(angleStep, cameraLook, -cameraRight);
            break;
        case '0':
            cameraLook = rotateVec(-angleStep, cameraLook, cameraUp);
            cameraUp = rotateVec(-angleStep, cameraUp, -prevCameraLook);
            cameraLook = rotateVec(-angleStep, cameraLook, -cameraRight);
            break;

        case '+':
            omega += 0.25;
            break;
        case '-':
            omega -= 0.25;
            break;
        default:
            break;
    }
}

void specialKeyListener(int key, int x, int y){
    point cameraRight = crossUnit(cameraLook, cameraUp);
    
    switch(key){
		case GLUT_KEY_DOWN:
            cameraLoc.x -= cameraLook.x*step;
            cameraLoc.y -= cameraLook.y*step;
            cameraLoc.z -= cameraLook.z*step;		
			break;
		case GLUT_KEY_UP:
            cameraLoc.x += cameraLook.x*step;
            cameraLoc.y += cameraLook.y*step;
            cameraLoc.z += cameraLook.z*step;	
			break;

		case GLUT_KEY_RIGHT:
            cameraLoc.x += cameraRight.x*step;
            cameraLoc.y += cameraRight.y*step;
            cameraLoc.z += cameraRight.z*step;
			break;
		case GLUT_KEY_LEFT:
            cameraLoc.x -= cameraRight.x*step;
            cameraLoc.y -= cameraRight.y*step;
            cameraLoc.z -= cameraRight.z*step;
			break;
		case GLUT_KEY_PAGE_DOWN:
            cameraLoc.x -= cameraUp.x*step;
            cameraLoc.y -= cameraUp.y*step;
            cameraLoc.z -= cameraUp.z*step;
			break;
		case GLUT_KEY_PAGE_UP:
            cameraLoc.x += cameraUp.x*step;
            cameraLoc.y += cameraUp.y*step;
            cameraLoc.z += cameraUp.z*step;
			break;

		case GLUT_KEY_INSERT:
			break;

		case GLUT_KEY_HOME:
			break;
		case GLUT_KEY_END:
			break;
		default:
			break;
	}
}

void mouseListener(int button, int state, int x, int y){

}


void animate(){
    angStep += omega*(pi/180.0);
    glutPostRedisplay();
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(cameraLoc.x,cameraLoc.y,cameraLoc.z,   
             cameraLoc.x+cameraLook.x,cameraLoc.y+cameraLook.y,cameraLoc.z+cameraLook.z,   
             cameraUp.x,cameraUp.y,cameraUp.z);
    glMatrixMode(GL_MODELVIEW);

    drawAxesFunc(drawAxes);
    drawGridFunc(drawGrid);
    draw3dGridFunc(draw3dGrid);


    glPushMatrix();
        glColor3d(1.0, 1.0, 1.0);    
        glTranslated(center.x, center.y, center.z);
        glBegin(GL_LINES);
            glVertex3d(rad*cos( (0*72+angStep)*pi/180.0), rad*sin( (0*72+angStep)*pi/180.0), 0);
            glVertex3d(rad*cos( (1*72+angStep)*pi/180.0), rad*sin( (1*72+angStep)*pi/180.0), 0);
            glVertex3d(rad*cos( (1*72+angStep)*pi/180.0), rad*sin( (1*72+angStep)*pi/180.0), 0);
            glVertex3d(rad*cos( (2*72+angStep)*pi/180.0), rad*sin( (2*72+angStep)*pi/180.0), 0);
            glVertex3d(rad*cos( (2*72+angStep)*pi/180.0), rad*sin( (2*72+angStep)*pi/180.0), 0);
            glVertex3d(rad*cos( (3*72+angStep)*pi/180.0), rad*sin( (3*72+angStep)*pi/180.0), 0);
            glVertex3d(rad*cos( (3*72+angStep)*pi/180.0), rad*sin( (3*72+angStep)*pi/180.0), 0);
            glVertex3d(rad*cos( (4*72+angStep)*pi/180.0), rad*sin( (4*72+angStep)*pi/180.0), 0);
            glVertex3d(rad*cos( (4*72+angStep)*pi/180.0), rad*sin( (4*72+angStep)*pi/180.0), 0);
            glVertex3d(rad*cos( (0*72+angStep)*pi/180.0), rad*sin( (0*72+angStep)*pi/180.0), 0);
        glEnd();
    glPopMatrix();

    double omega_rad = omega*(pi/180.0);
    double dist = dropHeight*cos(dropAngle*pi/180)*sin( angleBetween(dropAxis, point(0,0,-1)) *(pi/180.0) );
    double curAngle = atan(omega_rad*omega_rad*(rad+dist) /9.8)*180.0/pi;

    for(int i=0; i<5; i++){
            point newCenter = point(rad*cos( (i*72+angStep)*pi/180.0), rad*sin( (i*72+angStep)*pi/180.0), 0);
            point curDropAxis = rotateVec(curAngle, dropAxis, newCenter);
            point temp = crossUnit(curDropAxis, newCenter);

            point tempA = unitPoint(rotateVec(dropAngle, curDropAxis, temp));
            point tempB = unitPoint(rotateVec(-dropAngle, curDropAxis, temp));

        glPushMatrix();
            glColor3d(1.0,1.0,1.0);
            glTranslated(center.x, center.y, center.z);
            glTranslated(rad*cos( (i*72+angStep)*pi/180.0), rad*sin( (i*72+angStep)*pi/180.0), 0);
            glBegin(GL_LINES);
                glVertex3d(0,0,0);
                glVertex3d(tempA.x*dropHeight, tempA.y*dropHeight, tempA.z*dropHeight);
                glVertex3d(0,0,0);
                glVertex3d(tempB.x*dropHeight, tempB.y*dropHeight, tempB.z*dropHeight);
            glEnd();
            
            point curWidth = crossUnit(curDropAxis, temp);
            point curLength = crossUnit(curWidth, curDropAxis);
            drawRectangle(seatWidth/2,dropHeight*sin(dropAngle*pi/180)+10,toPoint(point(0,0,0), curDropAxis, dropHeight*cos(dropAngle*pi/180.0)),
             curWidth, curLength, point(1.0,0,0));

            drawLine(rotateVec(dropAngle, curDropAxis, temp), point(0,0,0), point(0,1,1), 100);
            drawLine(curDropAxis, point(0,0,0), point(0,0,1), 100);
            drawLine(temp, toPoint(point(0,0,0), curDropAxis, dropHeight*cos(dropAngle*pi/180.0)), point(0,0,1), 100);
        glPopMatrix();
    }



    

// double omega = 0.05;
// point center(0,0,0);
// double rad = 60;
// point dropAxis(0,0,1);
// double dropAngle = 30;


    //  TASK 1
    // point cubeCol[6] = {
    //     point(1.0, 1.0, 1.0),
    //     point(1.0, 0.0, 1.0),
    //     point(1.0, 1.0, 0.0),
    //     point(1.0, 0.0, 0.0),
    //     point(0.0, 1.0, 1.0),
    //     point(0.0, 0.0, 1.0)
    // };
    // drawCube(25, point(0, 0, 0), point(0,1,1), cubeCol);
    // drawSquare(15, point(0,0,0), point(0,1,1), point(1,-1,1), point(1,0,0));

    // drawRectangle(30, 10, point(0,0,0), point(1, 1, 1), point(1.0, 0.5, 0));
    // glColor3d(1, 0, 0);
    // glBegin(GL_LINES);
    // glVertex3d(-50, -50, -50);
    // glVertex3d(50, 50, 50);
    // glEnd();

    glutSwapBuffers();
}

void init(){
    glClearColor(0, 0, 0, 0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(80, 1, 1, 1000.0);
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_DEPTH_TEST);
}


