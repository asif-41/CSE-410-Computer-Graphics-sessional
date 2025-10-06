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

// point cylStart = point(0, 0, cylRad);

//  TASK 2
bool drawGrid = true;
bool drawAxes = true;
bool draw3dGrid = false;

double step = 1.0;
double angleStep = 2.5;
double incStep = 4.0;

double cubeRadius = 60;
double cubeVel = 2.0;
double cubeRadLimitH = 60.0;
double cubeRadLimitL = 30.0;

double faceDist = 60;
double faceDistVel = 2.0;
double faceDistLimitH = 60.0;
double faceDistLimitL = 30.0;

double faceSide = 120;
double faceSideVel = 8.0;
double faceSideLimitH = 120.0;
double faceSideLimitL = 0.0;


double angX = 30.0;
double angZ = 30.0;
double lenX = 100.0;
double lenY = 100.0;
point planeMid = point(0,0,0);
point planeColor = point(0,1,1);
point cylStart = toPoint(point(0,0,0), rotateVec(90-angZ, rotateVec(angX, point(1,0,0), point(0,1,0)), point(0,0,1)), cylRad);

point cylUp = rotateVec(90-angZ, rotateVec(angX, point(1,0,0), point(0,1,0)), point(0,0,1));
point cylAxis = crossUnit(cylUp, point(0,1,0));
point cylForward = crossUnit(cylUp, cylAxis);

point rectAxis1_W = cylAxis;
point rectAxis1_L = cylForward;
point rectAxis2_L = cylUp;
point rectAxis2_W = cylAxis;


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



        case 'w':
            l = cylRad*cylAngStep*pi/180.0;
            temp = rectAxis1_L;
            cylStart = toPoint(cylStart, cylForward, l);
            rectAxis1_L = rotateVec(-cylAngStep, rectAxis1_L, rectAxis2_L);
            rectAxis2_L = rotateVec(-cylAngStep, rectAxis2_L, -temp);
            break;
        case 's':
            l = cylRad*cylAngStep*pi/180.0;
            temp = rectAxis1_L;
            cylStart = toPoint(cylStart, cylForward, -l);
            rectAxis1_L = rotateVec(cylAngStep, rectAxis1_L, rectAxis2_L);
            rectAxis2_L = rotateVec(cylAngStep, rectAxis2_L, -temp);
            break;
        case 'd':
            temp1 = toPoint(cylStart, cylAxis, cylHeight/2);
            temp = cylAxis;
            cylAxis = rotateVec(-cylAngStep, cylAxis, cylForward);
            cylForward = rotateVec(-cylAngStep, cylForward, -temp);
            cylStart = toPoint(temp1, -cylAxis, cylHeight/2);

            rectAxis1_L = rotateVec3d(-cylAngStep, rectAxis1_L, cylUp);
            rectAxis1_W = cylAxis;
            rectAxis2_L = crossUnit(rectAxis1_W, rectAxis1_L);
            rectAxis2_W = rectAxis1_W;
            break;
        case 'a':  
            temp1 = toPoint(cylStart, cylAxis, cylHeight/2);    
            temp = cylAxis;
            cylAxis = rotateVec(cylAngStep, cylAxis, cylForward);
            cylForward = rotateVec(cylAngStep, cylForward, -temp);
            cylStart = toPoint(temp1, -cylAxis, cylHeight/2);

            rectAxis1_L = rotateVec3d(cylAngStep, rectAxis1_L, cylUp);
            rectAxis1_W = cylAxis;
            rectAxis2_L = crossUnit(rectAxis1_W, rectAxis1_L);
            rectAxis2_W = rectAxis1_W;
            break;
        case '+':
            cubeRadius += incStep;
            cubeRadLimitH += incStep;
            cubeRadLimitL += incStep/2.0;

            faceDist += incStep;
            faceDistLimitH += incStep;
            faceDistLimitL += incStep/2.0;

            l = incStep * faceSide / (faceDist-incStep);
            faceSide += l;
            faceSideLimitH += l;
            faceSideLimitL += l/2;
            break;
        case '-':
            cubeRadius -= incStep;
            cubeRadLimitH -= incStep;
            cubeRadLimitL -= incStep/2.0;

            faceDist -= incStep;
            faceDistLimitH -= incStep;
            faceDistLimitL -= incStep/2.0;

            l = incStep * faceSide / (faceDist+incStep);
            faceSide -= l;
            faceSideLimitH -= l;
            faceSideLimitL -= l/2;        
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
            if(faceDist-faceDistVel >= faceDistLimitL) faceDist -= faceDistVel;
            if(faceSide-faceSideVel >= faceSideLimitL) faceSide -= faceSideVel;
            if(cubeRadius-cubeVel >= cubeRadLimitL) cubeRadius -= cubeVel;
			break;
		case GLUT_KEY_END:
            if(faceDist+faceDistVel <= faceDistLimitH) faceDist += faceDistVel;
            if(faceSide+faceSideVel <= faceSideLimitH) faceSide += faceSideVel;
            if(cubeRadius+cubeVel <= cubeRadLimitH) cubeRadius += cubeVel;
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


    //  plane draw
    point normal = rotateVec(angX, point(1,0,0), point(0,1,0));
    normal = rotateVec(90-angZ, normal, point(0,0,1));

    point axisW = crossUnit(normal, point(0,0,1));
    point axisL = crossUnit(axisW, normal);
    drawRectangle(lenY/2, lenX/2, planeMid, axisW, axisL, planeColor);

    cylUp = normal;
    cylForward = crossUnit(cylUp, cylAxis);

    drawPoint(toPoint(cylStart, cylAxis, cylHeight/2), point(0.0,0.0,0.0));
    drawLine(cylAxis, cylStart, point(1,1,1), 100);
    drawLine(cylForward, toPoint(cylStart, cylAxis, cylHeight/2), point(1,1,1), 100);
    drawLine(cylUp, toPoint(cylStart, cylAxis, cylHeight/2), point(1,1,1), 100);
    drawLine(rectAxis1_W, toPoint(cylStart, cylAxis, cylHeight/2), point(0,1,0), 100);
    drawLine(rectAxis1_L, toPoint(cylStart, cylAxis, cylHeight/2), point(0,1,0), 100);
    drawLine(rectAxis2_L, toPoint(cylStart, cylAxis, cylHeight/2), point(0,0,1), 100);
    drawLine(rectAxis2_W, toPoint(cylStart, cylAxis, cylHeight/2), point(0,0,1), 100);

    //  TASK 3
    drawCylinder(cylHeight, cylRad, cylStart, cylAxis, point(0,0,0.75), 100, 100 );
    drawRectangle(cylHeight/2, cylRad, toPoint(cylStart, cylAxis, cylHeight/2), rectAxis1_W, rectAxis1_L, point(0.75,0,0));
    drawRectangle(cylHeight/2, cylRad, toPoint(cylStart, cylAxis, cylHeight/2), rectAxis2_W, rectAxis2_L, point(0.75,0,0));

    //  TASK 2
    // drawSphere(cubeRadius, point(0, 0, 0), point(1.0,0,0), 100, 100);
    
    // drawSquare(faceSide/2, point(0,0,faceDist), point(1,0,0), point(0,1,0), point(1,1,1));
    // drawSquare(faceSide/2, point(0,0,-faceDist), point(1,0,0), point(0,1,0), point(1,1,1));
    // drawSquare(faceSide/2, point(0,faceDist,0), point(1,0,0), point(0,0,1), point(1,1,1));
    // drawSquare(faceSide/2, point(0,-faceDist,0), point(1,0,0), point(0,0,1), point(1,1,1));
    // drawSquare(faceSide/2, point(faceDist,0,0), point(0,1,0), point(0,0,1), point(1,1,1));
    // drawSquare(faceSide/2, point(-faceDist,0,0), point(0,1,0), point(0,0,1), point(1,1,1));

    // drawPartCylinder(180,90,faceSide, faceDist-faceSide/2, point(-faceSide/2, faceSide/2, faceSide/2), point(1,0,0), point(0,1,0), 100, 100);
    // drawPartCylinder(-180,-90,faceSide, faceDist-faceSide/2, point(-faceSide/2, -faceSide/2, faceSide/2), point(1,0,0), point(0,1,0), 100, 100);
    // drawPartCylinder(-90,0,faceSide, faceDist-faceSide/2, point(-faceSide/2, -faceSide/2, -faceSide/2), point(1,0,0), point(0,1,0), 100, 100);
    // drawPartCylinder(0,90,faceSide, faceDist-faceSide/2, point(-faceSide/2, faceSide/2, -faceSide/2), point(1,0,0), point(0,1,0), 100, 100);
    
    // drawPartCylinder(0,-90,faceSide, faceDist-faceSide/2, point(faceSide/2, -faceSide/2, faceSide/2), point(0,1,0), point(0,1,0), 100, 100);
    // drawPartCylinder(-180,-90,faceSide, faceDist-faceSide/2, point(-faceSide/2, -faceSide/2, faceSide/2), point(0,1,0), point(0,1,0), 100, 100);
    // drawPartCylinder(90,180,faceSide, faceDist-faceSide/2, point(-faceSide/2, -faceSide/2, -faceSide/2), point(0,1,0), point(0,1,0), 100, 100);
    // drawPartCylinder(0,90,faceSide, faceDist-faceSide/2, point(faceSide/2, -faceSide/2, -faceSide/2), point(0,1,0), point(0,1,0), 100, 100);
    
    // drawPartCylinder(0,90,faceSide, faceDist-faceSide/2, point(faceSide/2, faceSide/2, -faceSide/2), point(0,0,1), point(0,1,0), 100, 100);
    // drawPartCylinder(0,-90,faceSide, faceDist-faceSide/2, point(faceSide/2, -faceSide/2, -faceSide/2), point(0,0,1), point(0,1,0), 100, 100);
    // drawPartCylinder(-180,-90,faceSide, faceDist-faceSide/2, point(-faceSide/2, -faceSide/2, -faceSide/2), point(0,0,1), point(0,1,0), 100, 100);
    // drawPartCylinder(180,90,faceSide, faceDist-faceSide/2, point(-faceSide/2, faceSide/2, -faceSide/2), point(0,0,1), point(0,1,0), 100, 100);
    
    // drawPartSphere(0,90,0,90,faceDist-faceSide/2, point(faceSide/2,faceSide/2,faceSide/2), point(1,0,0), 100, 100);
    // drawPartSphere(0,90,0,-90,faceDist-faceSide/2, point(faceSide/2,faceSide/2,-faceSide/2), point(1,0,0), 100, 100);
    // drawPartSphere(0,-90,0,-90,faceDist-faceSide/2, point(faceSide/2,-faceSide/2,-faceSide/2), point(1,0,0), 100, 100);
    // drawPartSphere(0,-90,0,90,faceDist-faceSide/2, point(faceSide/2,-faceSide/2,faceSide/2), point(1,0,0), 100, 100);
    // drawPartSphere(90,180,90,180,faceDist-faceSide/2, point(-faceSide/2,faceSide/2,faceSide/2), point(1,0,0), 100, 100);
    // drawPartSphere(90,180,-180,-90,faceDist-faceSide/2, point(-faceSide/2,faceSide/2,-faceSide/2), point(1,0,0), 100, 100);
    // drawPartSphere(-180,-90,-90,-180,faceDist-faceSide/2, point(-faceSide/2,-faceSide/2,-faceSide/2), point(1,0,0), 100, 100);
    // drawPartSphere(-180,-90,90,180,faceDist-faceSide/2, point(-faceSide/2,-faceSide/2,faceSide/2), point(1,0,0), 100, 100);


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


