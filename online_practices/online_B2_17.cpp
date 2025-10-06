#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <windows.h>
#include <GL/glut.h>

#include "myFunc/openGL_custom_func.h"
#include "myFunc/openGL_custom_func.cpp"

#define pi (2*acos(-0.0))
#define EPS 1e-8

//  TASK 3
double cylRad = 15;
double cylHeight = 10;
double cylAngStep = 5;

//  TASK 2
bool drawGrid = false;
bool drawAxes = false;
bool draw3dGrid = false;

double step = 1.0;
double angleStep = 2.5;
double incStep = 4.0;




//  SOLAR SYSTEM
point pathColor = point(1,1,1);
double mercuryPathRad = 30;
double venusPathRad = 50;
double earthPathRad = 70;
double moonPathRad = 12;

point sunCenter = point(0,0,0);
point sunColor = point(0.921, 0.713, 0.141);
double sunRadius = 12;

point mercuryCenter = point(mercuryPathRad,0,0);
point mercuryColor = point(0.835, 0.043, 0.062);
double mercuryRadius = 4;

point venusCenter = point(venusPathRad,0,0);
point venusColor = point(0.850, 0.788, 0.792);
double venusRadius = 5;

point earthCenter = point(earthPathRad,0,0);
point earthColor = point(0.094, 0.780, 0.905);
double earthRadius = 8;

point moonCenter = point(earthPathRad+moonPathRad,0,0);
point moonColor = point(0.678, 0.749, 0.760);
double moonRadius = 2;

double mercuryCurAngle = 0;
double mercuryAngleVel = 2;
double venusCurAngle = 0;
double venusAngleVel = 1.75;
double earthCurAngle = 0;
double earthAngleVel = 1.5;
double moonCurAngle = 0;
double moonAngleVel = 4.0;




//  TASK 1
point cameraLoc = point(90, 90, 50);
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

    double l;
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
        case '-':
            temp = rotateVec(-angleStep, point(1,0,0), point(0,1,0)); 

            cameraLoc = point(cameraLoc.x*cos(-angleStep*pi/180)+cameraLoc.y*sin(-angleStep*pi/180),
                              -cameraLoc.x*sin(-angleStep*pi/180)+cameraLoc.y*cos(-angleStep*pi/180), cameraLoc.z);
            cameraLook = point(cameraLook.x*cos(-angleStep*pi/180)+cameraLook.y*sin(-angleStep*pi/180),
                              -cameraLook.x*sin(-angleStep*pi/180)+cameraLook.y*cos(-angleStep*pi/180), cameraLook.z);
            cameraUp = point(cameraUp.x*cos(-angleStep*pi/180)+cameraUp.y*sin(-angleStep*pi/180),
                              -cameraUp.x*sin(-angleStep*pi/180)+cameraUp.y*cos(-angleStep*pi/180), cameraUp.z);
            break;
        case '+':
            temp = rotateVec(angleStep, point(1,0,0), point(0,1,0)); 

            cameraLoc = point(cameraLoc.x*cos(angleStep*pi/180)+cameraLoc.y*sin(angleStep*pi/180),
                              -cameraLoc.x*sin(angleStep*pi/180)+cameraLoc.y*cos(angleStep*pi/180), cameraLoc.z);
            cameraLook = point(cameraLook.x*cos(angleStep*pi/180)+cameraLook.y*sin(angleStep*pi/180),
                              -cameraLook.x*sin(angleStep*pi/180)+cameraLook.y*cos(angleStep*pi/180), cameraLook.z);
            cameraUp = point(cameraUp.x*cos(angleStep*pi/180)+cameraUp.y*sin(angleStep*pi/180),
                              -cameraUp.x*sin(angleStep*pi/180)+cameraUp.y*cos(angleStep*pi/180), cameraUp.z);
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
    mercuryCurAngle -= mercuryAngleVel;
    venusCurAngle -= venusAngleVel;
    earthCurAngle -= earthAngleVel;
    moonCurAngle -= moonAngleVel;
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

    mercuryCenter = point(mercuryPathRad*sin(mercuryCurAngle*pi/180.0), mercuryPathRad*3.0/4.0*cos(mercuryCurAngle*pi/180.0), 0);
    venusCenter = point(venusPathRad*sin(venusCurAngle*pi/180.0), venusPathRad*3.0/4.0*cos(venusCurAngle*pi/180.0), 0);
    earthCenter = point(earthPathRad*sin(earthCurAngle*pi/180.0), earthPathRad*3.0/4.0*cos(earthCurAngle*pi/180.0), 0);
    moonCenter = point( earthCenter.x+moonPathRad*sin(moonCurAngle*pi/180.0), earthCenter.y+moonPathRad*3.0/4.0*cos(moonCurAngle*pi/180.0), 0);

    drawSphere(sunRadius, sunCenter, sunColor, 100, 100);
    drawSphere(mercuryRadius, mercuryCenter, mercuryColor, 100, 100);
    drawSphere(venusRadius, venusCenter, venusColor, 100, 100);
    drawSphere(earthRadius, earthCenter, earthColor, 100, 100);
    drawSphere(moonRadius, moonCenter, moonColor, 100, 100);
    
    drawEllipse(mercuryPathRad,mercuryPathRad*3.0/4.0, sunCenter, point(1,0,0), point(0,1,0), pathColor, 100);
    drawEllipse(venusPathRad,venusPathRad*3.0/4.0, sunCenter, point(1,0,0), point(0,1,0), pathColor, 100);
    drawEllipse(earthPathRad,earthPathRad*3.0/4.0, sunCenter, point(1,0,0), point(0,1,0), pathColor, 100);
    drawEllipse(moonPathRad,moonPathRad*3.0/4.0, earthCenter, point(1,0,0), point(0,1,0), pathColor, 100);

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


