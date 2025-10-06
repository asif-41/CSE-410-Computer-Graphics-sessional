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

double len = 40;


//  TASK 1
point cameraLoc = point(100, 100, 100);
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




point G_axis_W = point(0,1,0);
point G_axis_L = point(1,0,0);
point G_mid = point(0,0,0);

point F_axis_W = point(0,1,0);
point F_axis_L = point(1,0,0);
point F_mid = toPoint( toPoint(G_mid, G_axis_L, len/2), F_axis_L, len/2);

point B_axis_W = point(0,1,0);
point B_axis_L = point(1,0,0);
point B_mid = toPoint( toPoint(G_mid, G_axis_L, -len/2), B_axis_L, -len/2);

point T_axis_W = point(0,1,0);
point T_axis_L = point(1,0,0);
point T_mid = toPoint( toPoint(F_mid, F_axis_L, len/2), T_axis_L, len/2);

point R_axis_W = point(0,1,0);
point R_axis_L = point(1,0,0);
point R_mid = toPoint( toPoint(G_mid, G_axis_W, len/2), R_axis_W, len/2);

point L_axis_W = point(0,1,0);
point L_axis_L = point(1,0,0);
point L_mid = toPoint( toPoint(G_mid, G_axis_W, -len/2), L_axis_W, -len/2);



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



void drawAxesFunc(){
    if(drawAxes){
        glPushMatrix();

        glTranslated(0, 0, 0);
        glColor3d(1.0, 1.0, 1.0);
        glBegin(GL_LINES);{

            // X-Axis
            glVertex3d(-100, 0, 0);
            glVertex3d(100, 0, 0);

            // X-Axis label
            glVertex3d(80, 10, 10);
            glVertex3d(80, 0, 0);
            glVertex3d(80, 0, 10);
            glVertex3d(80, 10, 0);
            
            // Y-Axis
            glVertex3d(0, -100, 0);
            glVertex3d(0, 100, 0);

            // Y-Axis label
            glVertex3d(5, 80, 5);
            glVertex3d(0, 80, 10);
            glVertex3d(10, 80, 10);
            glVertex3d(0, 80, 0);
            
            // Z-Axis
            glVertex3d(0, 0, -100);
            glVertex3d(0, 0, 100);
        }glEnd();

        glPopMatrix();
    }
}

void drawGridFunc(){
    if(drawGrid){
        glPushMatrix();
        
        glTranslated(0, 0, 0);
        glColor3d(1.0, 1.0, 1.0);
        glBegin(GL_LINES);{
            for(int i=-19; i<20; i++){
                // X-Axis
                glVertex3d(-100, i*5, 0);
                glVertex3d(100, i*5, 0);
                
                // Y-Axis
                glVertex3d(i*5, -100, 0);
                glVertex3d(i*5, 100, 0);
            }
        }glEnd();
        glPopMatrix();
    }
}

void draw3dGridFunc(){
    if(draw3dGrid){
        glPushMatrix();
        
        glTranslated(0, 0, 0);
        glColor3d(1.0, 1.0, 1.0);
        glBegin(GL_LINES);{
            for(int i=-9; i<10; i++){
                {
                    // X-Y Plane
                    // X-Axis
                    glVertex3d(-100, i*10, 0);
                    glVertex3d(100, i*10, 0);                
                    // Y-Axis
                    glVertex3d(i*10, -100, 0);
                    glVertex3d(i*10, 100, 0);
                }
                {
                    // X-Z Plane
                    // X-Axis
                    glVertex3d(-100, 0, i*10);
                    glVertex3d(100, 0, i*10);                
                    // Z-Axis
                    glVertex3d(i*10, 0, -100);
                    glVertex3d(i*10, 0, 100);
                }
                {
                    // Z-Y Plane
                    // Z-Axis
                    glVertex3d(0, i*10, -100);
                    glVertex3d(0, i*10, 100);                
                    // Y-Axis
                    glVertex3d(0, -100, i*10);
                    glVertex3d(0, 100, i*10);
                }
            }
        }glEnd();
        glPopMatrix();
    }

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



        case 'w':
            break;
        case 's':
            break;
        case 'd':
            temp = rotateVec(-angleStep, point(1,0,0), point(0,1,0)); 

            cameraLoc = point(cameraLoc.x*cos(-angleStep*pi/180)+cameraLoc.y*sin(-angleStep*pi/180),
                              -cameraLoc.x*sin(-angleStep*pi/180)+cameraLoc.y*cos(-angleStep*pi/180), cameraLoc.z);
            cameraLook = point(cameraLook.x*cos(-angleStep*pi/180)+cameraLook.y*sin(-angleStep*pi/180),
                              -cameraLook.x*sin(-angleStep*pi/180)+cameraLook.y*cos(-angleStep*pi/180), cameraLook.z);
            cameraUp = point(cameraUp.x*cos(-angleStep*pi/180)+cameraUp.y*sin(-angleStep*pi/180),
                              -cameraUp.x*sin(-angleStep*pi/180)+cameraUp.y*cos(-angleStep*pi/180), cameraUp.z);
            break;
        case 'a':
            temp = rotateVec(angleStep, point(1,0,0), point(0,1,0)); 

            cameraLoc = point(cameraLoc.x*cos(angleStep*pi/180)+cameraLoc.y*sin(angleStep*pi/180),
                              -cameraLoc.x*sin(angleStep*pi/180)+cameraLoc.y*cos(angleStep*pi/180), cameraLoc.z);
            cameraLook = point(cameraLook.x*cos(angleStep*pi/180)+cameraLook.y*sin(angleStep*pi/180),
                              -cameraLook.x*sin(angleStep*pi/180)+cameraLook.y*cos(angleStep*pi/180), cameraLook.z);
            cameraUp = point(cameraUp.x*cos(angleStep*pi/180)+cameraUp.y*sin(angleStep*pi/180),
                              -cameraUp.x*sin(angleStep*pi/180)+cameraUp.y*cos(angleStep*pi/180), cameraUp.z);
            break;


        case 'r':
            {
                double l = angleBetween(G_axis_W, R_axis_W);
                l = round(l);
                if(l-angleStep < 0) break;
                temp = crossUnit(R_axis_W, R_axis_L);

                R_axis_W = rotateVec(angleStep, R_axis_W, temp);
                R_axis_L = crossUnit(temp, R_axis_W);
                break;
            }
        case 'R':
            {
                double l = angleBetween(G_axis_W, R_axis_W);
                l = round(l);
                if(l+angleStep > 90) break;
                temp = crossUnit(R_axis_W, R_axis_L);

                R_axis_W = rotateVec(-angleStep, R_axis_W, temp);
                R_axis_L = crossUnit(temp, R_axis_W);
                break;
            }


        case 'L':
            {
                double l = angleBetween(G_axis_W, L_axis_W);
                l = round(l);
                if(l+angleStep > 90) break;
                temp = crossUnit(L_axis_W, L_axis_L);

                L_axis_W = rotateVec(angleStep, L_axis_W, temp);
                L_axis_L = crossUnit(temp, L_axis_W);
                break;
            }
        case 'l':
            {
                double l = angleBetween(G_axis_W, L_axis_W);
                l = round(l);
                if(l-angleStep < 0) break;
                temp = crossUnit(L_axis_W, L_axis_L);

                L_axis_W = rotateVec(-angleStep, L_axis_W, temp);
                L_axis_L = crossUnit(temp, L_axis_W);
                break;
            }


        case 'b':
            {
                double l = angleBetween(G_axis_L, B_axis_L);
                l = round(l);
                if(l-angleStep < 0) break;
                temp = crossUnit(B_axis_L, B_axis_W);

                B_axis_L = rotateVec(angleStep, B_axis_L, temp);
                B_axis_W = crossUnit(temp, B_axis_L);
                break;
            }
        case 'B':
            {
                double l = angleBetween(G_axis_L, B_axis_L);
                l = round(l);
                if(l+angleStep > 90) break;
                temp = crossUnit(B_axis_L, B_axis_W);

                B_axis_L = rotateVec(-angleStep, B_axis_L, temp);
                B_axis_W = crossUnit(temp, B_axis_L);
                break;
            }


        case 'F':
            {
                double l = angleBetween(G_axis_L, F_axis_L);
                l = round(l);
                if(l+angleStep > 90) break;
                temp = crossUnit(F_axis_L, F_axis_W);

                F_axis_L = rotateVec(angleStep, F_axis_L, temp);
                F_axis_W = crossUnit(temp, F_axis_L);

                temp = crossUnit(T_axis_L, T_axis_W);

                T_axis_L = rotateVec(angleStep, T_axis_L, temp);
                T_axis_W = crossUnit(temp, T_axis_L);
                break;
            }
        case 'f':
            {
                double l = angleBetween(G_axis_L, F_axis_L);
                l = round(l);
                if(l-angleStep < 0) break;
                temp = crossUnit(F_axis_L, F_axis_W);

                F_axis_L = rotateVec(-angleStep, F_axis_L, temp);
                F_axis_W = crossUnit(temp, F_axis_L);
                
                temp = crossUnit(T_axis_L, T_axis_W);

                T_axis_L = rotateVec(-angleStep, T_axis_L, temp);
                T_axis_W = crossUnit(temp, T_axis_L);
                break;
            }


        case 'T':
            {
                double l = angleBetween(F_axis_L, T_axis_L);
                l = round(l);
                if(l+angleStep > 90) break;
                temp = crossUnit(T_axis_L, T_axis_W);

                T_axis_L = rotateVec(angleStep, T_axis_L, temp);
                T_axis_W = crossUnit(temp, T_axis_L);
                break;
            }
        case 't':
            {
                double l = angleBetween(F_axis_L, T_axis_L);
                l = round(l);
                if(l-angleStep < 0) break;
                temp = crossUnit(T_axis_L, T_axis_W);

                T_axis_L = rotateVec(-angleStep, T_axis_L, temp);
                T_axis_W = crossUnit(temp, T_axis_L);
                break;
            }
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

    drawAxesFunc();
    drawGridFunc();
    draw3dGridFunc();



    F_mid = toPoint( toPoint(G_mid, G_axis_L, len/2), F_axis_L, len/2);
    B_mid = toPoint( toPoint(G_mid, G_axis_L, -len/2), B_axis_L, -len/2);
    T_mid = toPoint( toPoint(F_mid, F_axis_L, len/2), T_axis_L, len/2);
    R_mid = toPoint( toPoint(G_mid, G_axis_W, len/2), R_axis_W, len/2);
    L_mid = toPoint( toPoint(G_mid, G_axis_W, -len/2), L_axis_W, -len/2);

    drawSquare(len/2, F_mid, F_axis_W, F_axis_L, point(1,0,0));
    drawSquare(len/2, B_mid, B_axis_W, B_axis_L, point(0,1,0));
    drawSquare(len/2, T_mid, T_axis_W, T_axis_L, point(0,0,1));
    drawSquare(len/2, G_mid, G_axis_W, G_axis_L, point(1,1,0));
    drawSquare(len/2, R_mid, R_axis_W, R_axis_L, point(0,1,1));
    drawSquare(len/2, L_mid, L_axis_W, L_axis_L, point(0.5,1,1));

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

