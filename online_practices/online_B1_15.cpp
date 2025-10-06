#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <windows.h>
#include <GL/glut.h>

#include "myFunc/openGL_custom_func.h"
#include "myFunc/openGL_custom_func.cpp"

#define pi (2*acos(-0.0))
#define EPS 1e-8

bool drawAxes = true;
bool drawGrid = false;
bool draw3dGrid = false;

double step = 1.0;
double angleStep = 5.0;

double r1 = 30;
double r2 = 15;
double r3 = 9;

point mainCircleCenter = point(0, 0, 0);
point mainCircleAxisW = point(1, 0, 0);
point mainCircleAxisL = point(0, 1, 0);
point mainCircleCol = point(1, 0, 0);
point mainCircleAxisCol = point(0,1,0);

point frstCircleCenter = point(r1+r2, 0, 0);
point frstCircleAxisW = point(1, 0, 0);
point frstCircleAxisL = point(0, 1, 0);
point frstCircleCol = point(0, 1, 0);
point frstCircleAxisCol = point(1,0,0);

point scndCircleCenter = point(r1+2*r2+r3, 0, 0);
point scndCircleAxisW = point(1, 0, 0);
point scndCircleAxisL = point(0, 1, 0);
point scndCircleCol = point(1, 0, 0);
point scndCircleAxisCol = point(0,0,1);


void rotateFirst(bool pos);
void rotateSecond(bool pos);




//  TASK 1
// point cameraLoc = point(100, 100, 50);
// point cameraLoc = point(100, 100, 100);
// point cameraUp = point(-1.0/sqrt(3), -1.0/sqrt(3), -1.0/sqrt(3)+3);
// point cameraLook = point(-1.0/sqrt(3), -1.0/sqrt(3), -1.0/sqrt(3));
// point cameraRight = point(-1.0/sqrt(2), 1.0/sqrt(2), 0);
point cameraLoc = point(0, 0, 100);
point cameraUp = point(0, 1, 0);
point cameraLook = point(0, 0, -1);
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

        case 'b':
            {
                rotateFirst(true);                
            }
            break;
        case 'v':
            {
                rotateFirst(false);
            }
            break;
        case 'm':
            {
                rotateSecond(true);
            }
            break;
        case 'n':
            {
                rotateSecond(false);
            }
            break;


        default:
            break;
    }
}

void rotateFirst(bool pos){
    if(pos){
                double presAng = angleBetween(frstCircleAxisW, scndCircleAxisW);
                point tempDist = scndCircleCenter - frstCircleCenter;

                point temp = frstCircleAxisW;
                frstCircleAxisW = rotateVec(angleStep, frstCircleAxisW, frstCircleAxisL);
                frstCircleAxisL = rotateVec(angleStep, frstCircleAxisL, -temp);

                double theta = r2*angleStep/r1;
                point str = frstCircleCenter-mainCircleCenter;
                temp = rotateVec(theta, str, crossUnit(point(0,0,1), str));
                frstCircleCenter = toPoint(mainCircleCenter, temp, r1+r2);

                scndCircleAxisW = rotateVec(-presAng, frstCircleAxisW, frstCircleAxisL);
                scndCircleAxisL = rotateVec(-presAng, frstCircleAxisL, -frstCircleAxisW);
                scndCircleCenter = toPoint(frstCircleCenter, 
                                            rotateVec(-angleStep, tempDist, crossUnit(tempDist, point(0,0,1))),
                                            r2+r3);
    }
    else{
                double presAng = angleBetween(frstCircleAxisW, scndCircleAxisW);
                point tempDist = scndCircleCenter - frstCircleCenter;

                point temp = frstCircleAxisW;
                frstCircleAxisW = rotateVec(-angleStep, frstCircleAxisW, frstCircleAxisL);
                frstCircleAxisL = rotateVec(-angleStep, frstCircleAxisL, -temp);

                double theta = r2*angleStep/r1;
                point str = frstCircleCenter-mainCircleCenter;
                temp = rotateVec(-theta, str, crossUnit(point(0,0,1), str));
                frstCircleCenter = toPoint(mainCircleCenter, temp, r1+r2);

                scndCircleAxisW = rotateVec(-presAng, frstCircleAxisW, frstCircleAxisL);
                scndCircleAxisL = rotateVec(-presAng, frstCircleAxisL, -frstCircleAxisW);
                scndCircleCenter = toPoint(frstCircleCenter, 
                                            rotateVec(angleStep, tempDist, crossUnit(tempDist, point(0,0,1))),
                                            r2+r3);
    }
}

void rotateSecond(bool pos){
    if(pos){
                point temp = scndCircleAxisW;
                scndCircleAxisW = rotateVec(angleStep, scndCircleAxisW, scndCircleAxisL);
                scndCircleAxisL = rotateVec(angleStep, scndCircleAxisL, -temp);

                double theta = r3*angleStep/r2;
                point str = scndCircleCenter-frstCircleCenter;
                temp = rotateVec(theta, str, crossUnit(point(0,0,1), str));
                scndCircleCenter = toPoint(frstCircleCenter, temp, r2+r3);
    }
    else{
                point temp = scndCircleAxisW;
                scndCircleAxisW = rotateVec(-angleStep, scndCircleAxisW, scndCircleAxisL);
                scndCircleAxisL = rotateVec(-angleStep, scndCircleAxisL, -temp);

                double theta = r3*angleStep/r2;
                point str = scndCircleCenter-frstCircleCenter;
                temp = rotateVec(-theta, str, crossUnit(point(0,0,1), str));
                scndCircleCenter = toPoint(frstCircleCenter, temp, r2+r3);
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
    glutPostRedisplay();
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(cameraLoc.x,cameraLoc.y,cameraLoc.z,   
             cameraLoc.x+cameraLook.x,cameraLoc.y+cameraLook.y,cameraLoc.z+cameraLook.z,   
             cameraUp.x,cameraUp.y,cameraUp.z);
    // gluLookAt(200,0,0,   
    //           0,0,0,
    //           0,0,1);
    glMatrixMode(GL_MODELVIEW);

    drawAxesFunc(drawAxes);
    drawGridFunc(drawGrid);
    draw3dGridFunc(draw3dGrid);

    drawCircle(r1, mainCircleCenter, mainCircleAxisW, mainCircleAxisL, mainCircleCol, 100);
    drawLine( mainCircleAxisW, mainCircleCenter, mainCircleAxisCol, 2*r1);
    drawLine( mainCircleAxisL, mainCircleCenter, mainCircleAxisCol, 2*r1);
    drawLine( rotateVec(45.0, mainCircleAxisW, mainCircleAxisL), mainCircleCenter, mainCircleAxisCol, 2*r1);
    drawLine( rotateVec(-45.0, mainCircleAxisW, mainCircleAxisL), mainCircleCenter, mainCircleAxisCol, 2*r1);
    
    drawCircle(r2, frstCircleCenter, frstCircleAxisW, frstCircleAxisL, frstCircleCol, 100);
    drawLine( frstCircleAxisW, frstCircleCenter, frstCircleAxisCol, 2*r2);
    drawLine( frstCircleAxisL, frstCircleCenter, frstCircleAxisCol, 2*r2);
    drawLine( rotateVec(45.0, frstCircleAxisW, frstCircleAxisL), frstCircleCenter, frstCircleAxisCol, 2*r2);
    drawLine( rotateVec(-45.0, frstCircleAxisW, frstCircleAxisL), frstCircleCenter, frstCircleAxisCol, 2*r2);
    
    drawCircle(r3, scndCircleCenter, scndCircleAxisW, scndCircleAxisL, scndCircleCol, 100);
    drawLine( scndCircleAxisW, scndCircleCenter, scndCircleAxisCol, 2*r3);
    drawLine( scndCircleAxisL, scndCircleCenter, scndCircleAxisCol, 2*r3);
    // drawLine( rotateVec(45.0, scndCircleAxisW, scndCircleAxisL), scndCircleCenter, scndCircleAxisCol, 2*r3);
    // drawLine( rotateVec(-45.0, scndCircleAxisW, scndCircleAxisL), scndCircleCenter, scndCircleAxisCol, 2*r3);


    glutSwapBuffers();
}

void init(){
    glClearColor(0, 0, 0, 0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(80, 1, 1, 500.0);
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_DEPTH_TEST);
}




