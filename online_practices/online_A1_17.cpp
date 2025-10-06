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
// double cylRad = 15;
// double cylHeight = 10;
// double cylAngStep = 5;

// point cylAxis = point(0,1,0);
// point cylForward = point(-1,0,0);
// point cylUp = point(0,0,1);

// point rectAxis1_W = cylAxis;
// point rectAxis1_L = cylForward;
// point rectAxis2_L = cylUp;
// point rectAxis2_W = cylAxis;

// point cylStart = point(30, 30, cylRad);

//  TASK 2
bool drawGrid = true;
bool drawAxes = true;
bool draw3dGrid = false;

double step = 1.0;
double angleStep = 2.5;
double incStep = 4.0;

//  TASK 1
point cameraLoc = point(70, 70, 50);
// point cameraLoc = point(100, 100, 100);
point cameraUp = point(-1.0/sqrt(3), -1.0/sqrt(3), -1.0/sqrt(3)+3);
point cameraLook = point(-1.0/sqrt(3), -1.0/sqrt(3), -1.0/sqrt(3));
// point cameraRight = point(-1.0/sqrt(2), 1.0/sqrt(2), 0);
// point cameraLoc = point(0, 0, 250);
// point cameraUp = point(0, 1, 0);
// point cameraLook = point(0, 0, -1);
// point cameraRight = point(1, 0, 0);



double cylAngStep = 10;
double cylRad = 3.0;
double cylWidth = 5.0;
double cylRadVel = 0.5;
double cylRadMin = 2.5;
double cylRadMax = 10;

double towerH = 5;
double towerL = 50;

double planeW = 40;
double planeL = 70;

point planeMid = point(1, 1, 2*cylRad);
point planeAxisW = point(1,0,0);
point planeAxisL = point(0,1,0);

point forwardAxis = point(0,1,0);
point cylAxis = point(1,0,0);
point cylUp = point(0,0,1);

point rectAxis1L = forwardAxis;
point rectAxis2L = cylUp;

point normal = crossUnit(planeAxisW, planeAxisL);
point whealA, whealB, whealC, whealD;

void updateWheal(){
    whealA = planeMid+unitPoint(planeAxisW)*(planeW/2-cylWidth/2)+unitPoint(planeAxisL)*(planeL/2)-normal*cylRad;
    whealB = planeMid+unitPoint(planeAxisW)*(planeW/2-cylWidth/2)-unitPoint(planeAxisL)*(planeL/2)-normal*cylRad;
    whealC = planeMid-unitPoint(planeAxisW)*(planeW/2+cylWidth/2)-unitPoint(planeAxisL)*(planeL/2)-normal*cylRad;
    whealD = planeMid-unitPoint(planeAxisW)*(planeW/2+cylWidth/2)+unitPoint(planeAxisL)*(planeL/2)-normal*cylRad;
}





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



        case 'w':
            l = cylRad*cylAngStep*pi/180.0;
            temp = rectAxis1L;
            whealA = toPoint(whealA, forwardAxis, l);
            whealB = toPoint(whealB, forwardAxis, l);
            whealC = toPoint(whealC, forwardAxis, l);
            whealD = toPoint(whealD, forwardAxis, l);

            rectAxis1L = rotateVec(-cylAngStep, rectAxis1L, rectAxis2L);
            rectAxis2L = rotateVec(-cylAngStep, rectAxis2L, -temp);

            planeMid = (whealA+toPoint(whealC, cylAxis, cylWidth))*(1.0/2.0)+normal*cylRad;
            break;
        case 's':
            l = cylRad*cylAngStep*pi/180.0;
            temp = rectAxis1L;
            whealA = toPoint(whealA, forwardAxis, -l);
            whealB = toPoint(whealB, forwardAxis, -l);
            whealC = toPoint(whealC, forwardAxis, -l);
            whealD = toPoint(whealD, forwardAxis, -l);

            rectAxis1L = rotateVec(cylAngStep, rectAxis1L, rectAxis2L);
            rectAxis2L = rotateVec(cylAngStep, rectAxis2L, -temp);

            planeMid = (whealA+toPoint(whealC, cylAxis, cylWidth))*(1.0/2.0)+normal*cylRad;
            break;
        case 'd':
            {  
                point tempA = toPoint(whealA, cylAxis, cylWidth/2);
                point tempB = toPoint(whealB, cylAxis, cylWidth/2);
                point tempC = toPoint(whealC, cylAxis, cylWidth/2);
                point tempD = toPoint(whealD, cylAxis, cylWidth/2);

                temp = cylAxis;
                cylAxis = rotateVec(-cylAngStep, cylAxis, forwardAxis);
                forwardAxis = rotateVec(-cylAngStep, forwardAxis, -temp);

                rectAxis1L = rotateVec3d(-cylAngStep, rectAxis1L, cylUp);
                rectAxis2L = crossUnit(cylAxis, rectAxis1L);

                whealA = toPoint(tempA, -cylAxis, cylWidth/2);
                whealB = toPoint(tempB, -cylAxis, cylWidth/2);
                whealC = toPoint(tempC, -cylAxis, cylWidth/2);
                whealD = toPoint(tempD, -cylAxis, cylWidth/2);

                planeMid = (whealA+toPoint(whealC, cylAxis, cylWidth))*(1.0/2.0)+normal*cylRad;
            }
            break;
        case 'a': 
            {
                point tempA = toPoint(whealA, cylAxis, cylWidth/2);
                point tempB = toPoint(whealB, cylAxis, cylWidth/2);
                point tempC = toPoint(whealC, cylAxis, cylWidth/2);
                point tempD = toPoint(whealD, cylAxis, cylWidth/2);

                temp = cylAxis;
                cylAxis = rotateVec(cylAngStep, cylAxis, forwardAxis);
                forwardAxis = rotateVec(cylAngStep, forwardAxis, -temp);

                rectAxis1L = rotateVec3d(cylAngStep, rectAxis1L, cylUp);
                rectAxis2L = crossUnit(cylAxis, rectAxis1L);

                whealA = toPoint(tempA, -cylAxis, cylWidth/2);
                whealB = toPoint(tempB, -cylAxis, cylWidth/2);
                whealC = toPoint(tempC, -cylAxis, cylWidth/2);
                whealD = toPoint(tempD, -cylAxis, cylWidth/2);
                
                planeMid = (whealA+toPoint(whealC, cylAxis, cylWidth))*(1.0/2.0)+normal*cylRad;
            } 
            break;

        case 'C':
            if(cylRad+cylRadVel <= cylRadMax){
                cylRad += cylRadVel;

                planeMid.z = 2*cylRad;
                updateWheal();
            }
            break;
        case 'X':
            if(cylRad-cylRadVel >= cylRadMin){
                cylRad -= cylRadVel;

                planeMid.z = 2*cylRad;
                updateWheal();
            }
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
    glMatrixMode(GL_MODELVIEW);

    drawAxesFunc(drawAxes);
    drawGridFunc(drawGrid);
    draw3dGridFunc(draw3dGrid);

    drawLine(crossUnit(planeAxisW, planeAxisL), toPoint(planeMid, crossUnit(planeAxisW, planeAxisL), towerH/2), point(1,0,0), towerH);
    drawLine(forwardAxis, toPoint(toPoint(planeMid, crossUnit(planeAxisW, planeAxisL), towerH), forwardAxis, towerL/2), point(1,0,0), towerL);
    drawRectangle(planeW/2, planeL/2, planeMid, planeAxisW, planeAxisL, point(0.729, 0.709, 0.709));
    
    drawCylinder(cylWidth, cylRad, whealA, cylAxis, point(0.729, 0.709, 0.709), 100, 100 );
    drawRectangle(cylWidth/2, cylRad, toPoint(whealA, cylAxis, cylWidth/2), cylAxis, rectAxis1L, point(0.75,0,0));
    drawRectangle(cylWidth/2, cylRad, toPoint(whealA, cylAxis, cylWidth/2), cylAxis, rectAxis2L, point(0.75,0,0));


    drawCylinder(cylWidth, cylRad, whealB, cylAxis, point(0.729, 0.709, 0.709), 100, 100 );
    drawRectangle(cylWidth/2, cylRad, toPoint(whealB, cylAxis, cylWidth/2), cylAxis, rectAxis1L, point(0.75,0,0));
    drawRectangle(cylWidth/2, cylRad, toPoint(whealB, cylAxis, cylWidth/2), cylAxis, rectAxis2L, point(0.75,0,0));

    drawCylinder(cylWidth, cylRad, whealC, cylAxis, point(0.729, 0.709, 0.709), 100, 100 );
    drawRectangle(cylWidth/2, cylRad, toPoint(whealC, cylAxis, cylWidth/2), cylAxis, rectAxis1L, point(0.75,0,0));
    drawRectangle(cylWidth/2, cylRad, toPoint(whealC, cylAxis, cylWidth/2), cylAxis, rectAxis2L, point(0.75,0,0));

    drawCylinder(cylWidth, cylRad, whealD, cylAxis, point(0.729, 0.709, 0.709), 100, 100 );
    drawRectangle(cylWidth/2, cylRad, toPoint(whealD, cylAxis, cylWidth/2), cylAxis, rectAxis1L, point(0.75,0,0));
    drawRectangle(cylWidth/2, cylRad, toPoint(whealD, cylAxis, cylWidth/2), cylAxis, rectAxis2L, point(0.75,0,0));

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
    updateWheal();
}


