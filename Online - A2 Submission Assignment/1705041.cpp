#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <windows.h>
#include <GL/glut.h>

#define pi (2*acos(-0.0))
#define EPS 1e-8

struct point{
    double x,y,z;
    point() {}
    point(double a, double b, double c){
        x = a;
        y = b;
        z = c;
    }
    point operator- () {
    	return point(-x,-y,-z);
  	}
};

//  TASK 2
bool drawGrid = false;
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


//  TASK 1
//point cameraLoc = point(100, 100, 50);
 point cameraLoc = point(200, 200, 200);
point cameraUp = point(-1.0/sqrt(3), -1.0/sqrt(3), -1.0/sqrt(3)+3);
point cameraLook = point(-1.0/sqrt(3), -1.0/sqrt(3), -1.0/sqrt(3));
// point cameraRight = point(-1.0/sqrt(2), 1.0/sqrt(2), 0);
// point cameraLoc = point(0, 0, 250);
// point cameraUp = point(0, 1, 0);
// point cameraLook = point(0, 0, -1);
// point cameraRight = point(1, 0, 0);





point crossUnit(point a, point b);
point unitPoint(point a);
point rotateVec(double angle, point a, point a_t);
point rotateVec3d(double angle, point vec, point wrt);
point toPoint(point strt, point dir, double len);
double angleBetween(point a, point b);

void drawAxesFunc();
void drawGridFunc();
void draw3dGridFunc();

void keyboardListener(unsigned char key, int x, int y);
void specialKeyListener(int key, int x, int y);
void mouseListener(int button, int state, int x, int y);

void drawPoint(point p, point col);
void drawLine(point dir, point strt, point col, double len);
void drawSquare(double hlfLen, point midPoint, point axisW, point axisL, point col);
void drawRectangle(double hlfWLen, double hlfLLen, point midPoint, point axisW, point axisL, point col);
void drawCube(double hfLen, point midPoint, point axis, point col[]);
void drawSphere(double rad, point c, point col, int slices, int stacks);
void drawPartSphere(double angXYL, double angXYH, double angXZL, double angXZH, double rad, point c, point col, int slices, int stacks);
void drawCylinder(double h, double r, point strt, point axis, point col, int slices, int stacks);
void drawPartCylinder(double angXYL, double angXYH, double h, double r, point strt, point axis, point col, int slices, int stacks);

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



void drawAxesFunc(){
    if(drawAxes){
        glPushMatrix();

        glTranslated(0, 0, 0);
        glColor3d(1.0, 1.0, 1.0);
        glBegin(GL_LINES);{

            // X-Axis
            glVertex3d(-200, 0, 0);
            glVertex3d(200, 0, 0);

            // X-Axis label
            glVertex3d(180, 10, 10);
            glVertex3d(180, 0, 0);
            glVertex3d(180, 0, 10);
            glVertex3d(180, 10, 0);

            // Y-Axis
            glVertex3d(0, -200, 0);
            glVertex3d(0, 200, 0);

            // Y-Axis label
            glVertex3d(5, 180, 5);
            glVertex3d(0, 180, 10);
            glVertex3d(10, 180, 10);
            glVertex3d(0, 180, 0);

            // Z-Axis
            glVertex3d(0, 0, -200);
            glVertex3d(0, 0, 200);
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
            cameraLook = rotateVec(-angleStep, cameraLook, cameraRight);
            break;
        case '2':
            cameraLook = rotateVec(+angleStep, cameraLook, cameraRight);
            break;
        case '3':
            cameraLook = rotateVec(angleStep, cameraLook, cameraUp);
            cameraUp = rotateVec(angleStep, cameraUp, prevCameraLook);
            break;
        case '4':
            cameraLook = rotateVec(-angleStep, cameraLook, cameraUp);
            cameraUp = rotateVec(-angleStep, cameraUp, prevCameraLook);
            break;
        case '5':
            cameraUp = rotateVec(-angleStep, cameraUp, -cameraRight);
            break;
        case '6':
            cameraUp = rotateVec(+angleStep, cameraUp, -cameraRight);
            break;

        //  online change here
        case '7':
            cameraLook = unitPoint(point(cameraUp.x-cameraRight.x, cameraUp.y-cameraRight.y, cameraUp.z-cameraRight.z));
            cameraUp = crossUnit(prevCameraLook, cameraLook);
            break;

        case '8':
            cameraLook = unitPoint(point(cameraUp.x+cameraRight.x, cameraUp.y+cameraRight.y, cameraUp.z+cameraRight.z));
            cameraUp = crossUnit(prevCameraLook, cameraLook);
            break;

        case '9':
            cameraLook = unitPoint(point(-cameraUp.x-cameraRight.x, -cameraUp.y-cameraRight.y, -cameraUp.z-cameraRight.z));
            cameraUp = crossUnit(prevCameraLook, cameraLook);
            break;

        case '0':
            cameraLook = unitPoint(point(-cameraUp.x+cameraRight.x, -cameraUp.y+cameraRight.y, -cameraUp.z+cameraRight.z));
            cameraUp = crossUnit(prevCameraLook, cameraLook);
            break;


        //  online change here
        case '+':
            cubeRadius += incStep;
            cubeRadLimitH += incStep;
            cubeRadLimitL += incStep/2.0;

            faceDist += incStep;
            faceDistLimitH += incStep;
            faceDistLimitL += incStep/2.0;

            faceSide += 2*incStep;
            faceSideLimitH += 2*incStep;
            break;
        case '-':
            cubeRadius -= incStep;
            cubeRadLimitH -= incStep;
            cubeRadLimitL -= incStep/2.0;

            faceDist -= incStep;
            faceDistLimitH -= incStep;
            faceDistLimitL -= incStep/2.0;

            faceSide -= 2*incStep;
            faceSideLimitH -= 2*incStep;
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

    drawAxesFunc();
    drawGridFunc();
    draw3dGridFunc();

    //  TASK 2
    drawSquare(faceSide/2, point(0,0,faceDist), point(1,0,0), point(0,1,0), point(1,1,1));
    drawSquare(faceSide/2, point(0,0,-faceDist), point(1,0,0), point(0,1,0), point(1,1,1));
    drawSquare(faceSide/2, point(0,faceDist,0), point(1,0,0), point(0,0,1), point(1,1,1));
    drawSquare(faceSide/2, point(0,-faceDist,0), point(1,0,0), point(0,0,1), point(1,1,1));
    drawSquare(faceSide/2, point(faceDist,0,0), point(0,1,0), point(0,0,1), point(1,1,1));
    drawSquare(faceSide/2, point(-faceDist,0,0), point(0,1,0), point(0,0,1), point(1,1,1));

    drawPartCylinder(180,90,faceSide, faceDist-faceSide/2, point(-faceSide/2, faceSide/2, faceSide/2), point(1,0,0), point(0,1,0), 100, 100);
    drawPartCylinder(-180,-90,faceSide, faceDist-faceSide/2, point(-faceSide/2, -faceSide/2, faceSide/2), point(1,0,0), point(0,1,0), 100, 100);
    drawPartCylinder(-90,0,faceSide, faceDist-faceSide/2, point(-faceSide/2, -faceSide/2, -faceSide/2), point(1,0,0), point(0,1,0), 100, 100);
    drawPartCylinder(0,90,faceSide, faceDist-faceSide/2, point(-faceSide/2, faceSide/2, -faceSide/2), point(1,0,0), point(0,1,0), 100, 100);

    drawPartCylinder(0,-90,faceSide, faceDist-faceSide/2, point(faceSide/2, -faceSide/2, faceSide/2), point(0,1,0), point(0,1,0), 100, 100);
    drawPartCylinder(-180,-90,faceSide, faceDist-faceSide/2, point(-faceSide/2, -faceSide/2, faceSide/2), point(0,1,0), point(0,1,0), 100, 100);
    drawPartCylinder(90,180,faceSide, faceDist-faceSide/2, point(-faceSide/2, -faceSide/2, -faceSide/2), point(0,1,0), point(0,1,0), 100, 100);
    drawPartCylinder(0,90,faceSide, faceDist-faceSide/2, point(faceSide/2, -faceSide/2, -faceSide/2), point(0,1,0), point(0,1,0), 100, 100);

    drawPartCylinder(0,90,faceSide, faceDist-faceSide/2, point(faceSide/2, faceSide/2, -faceSide/2), point(0,0,1), point(0,1,0), 100, 100);
    drawPartCylinder(0,-90,faceSide, faceDist-faceSide/2, point(faceSide/2, -faceSide/2, -faceSide/2), point(0,0,1), point(0,1,0), 100, 100);
    drawPartCylinder(-180,-90,faceSide, faceDist-faceSide/2, point(-faceSide/2, -faceSide/2, -faceSide/2), point(0,0,1), point(0,1,0), 100, 100);
    drawPartCylinder(180,90,faceSide, faceDist-faceSide/2, point(-faceSide/2, faceSide/2, -faceSide/2), point(0,0,1), point(0,1,0), 100, 100);

    drawPartSphere(0,90,0,90,faceDist-faceSide/2, point(faceSide/2,faceSide/2,faceSide/2), point(1,0,0), 100, 100);
     drawPartSphere(0,90,0,-90,faceDist-faceSide/2, point(faceSide/2,faceSide/2,-faceSide/2), point(1,0,0), 100, 100);
     drawPartSphere(0,-90,0,-90,faceDist-faceSide/2, point(faceSide/2,-faceSide/2,-faceSide/2), point(1,0,0), 100, 100);
     drawPartSphere(0,-90,0,90,faceDist-faceSide/2, point(faceSide/2,-faceSide/2,faceSide/2), point(1,0,0), 100, 100);
     drawPartSphere(90,180,90,180,faceDist-faceSide/2, point(-faceSide/2,faceSide/2,faceSide/2), point(1,0,0), 100, 100);
     drawPartSphere(90,180,-180,-90,faceDist-faceSide/2, point(-faceSide/2,faceSide/2,-faceSide/2), point(1,0,0), 100, 100);
     drawPartSphere(-180,-90,-90,-180,faceDist-faceSide/2, point(-faceSide/2,-faceSide/2,-faceSide/2), point(1,0,0), 100, 100);
     drawPartSphere(-180,-90,90,180,faceDist-faceSide/2, point(-faceSide/2,-faceSide/2,faceSide/2), point(1,0,0), 100, 100);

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




void drawPoint(point p, point col){
    glPushMatrix();
    glColor3d(col.x,col.y,col.z);
    glBegin(GL_POINTS);
    glVertex3d(p.x,p.y,p.z);
    glEnd();
    glPopMatrix();
}

void drawSquare(double hlfLen, point midPoint, point axisW, point axisL, point col){
    double a = hlfLen*2;

    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(midPoint.x, midPoint.y, midPoint.z);

    glBegin(GL_QUADS);{
        glVertex3d(axisW.x*a/2+axisL.x*a/2, axisW.y*a/2+axisL.y*a/2, axisW.z*a/2+axisL.z*a/2);
        glVertex3d(axisW.x*a/2-axisL.x*a/2, axisW.y*a/2-axisL.y*a/2, axisW.z*a/2-axisL.z*a/2);
        glVertex3d(-axisW.x*a/2-axisL.x*a/2, -axisW.y*a/2-axisL.y*a/2, -axisW.z*a/2-axisL.z*a/2);
        glVertex3d(-axisW.x*a/2+axisL.x*a/2, -axisW.y*a/2+axisL.y*a/2, -axisW.z*a/2+axisL.z*a/2);
    }glEnd();
    glPopMatrix();
}

void drawRectangle(double hlfWLen, double hlfLLen, point midPoint, point axisW, point axisL, point col){
    double a = hlfWLen*2;
    double b = hlfLLen*2;
    axisW = unitPoint(axisW);
    axisL = unitPoint(axisL);

    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(midPoint.x, midPoint.y, midPoint.z);

    glBegin(GL_QUADS);{
        glVertex3d(axisW.x*a/2+axisL.x*b/2, axisW.y*a/2+axisL.y*b/2, axisW.z*a/2+axisL.z*b/2);
        glVertex3d(axisW.x*a/2-axisL.x*b/2, axisW.y*a/2-axisL.y*b/2, axisW.z*a/2-axisL.z*b/2);
        glVertex3d(-axisW.x*a/2-axisL.x*b/2, -axisW.y*a/2-axisL.y*b/2, -axisW.z*a/2-axisL.z*b/2);
        glVertex3d(-axisW.x*a/2+axisL.x*b/2, -axisW.y*a/2+axisL.y*b/2, -axisW.z*a/2+axisL.z*b/2);
    }glEnd();
    glPopMatrix();
}

void drawCube(double hfLen, point midPoint, point axis, point col[]){

    double a = hfLen*2;
    point rotAxis = crossUnit(point(0,0,1), axis);
    double rotAng = angleBetween(point(0,0,1), axis);

    glPushMatrix();
    glTranslated(midPoint.x, midPoint.y, midPoint.z);
    glRotated(rotAng, rotAxis.x, rotAxis.y, rotAxis.z);
    glBegin(GL_QUADS);{
        // front
        glColor3d(col[0].x, col[0].y, col[0].z);
        glVertex3d(-a/2.0, +a/2.0, -a/2.0);
        glVertex3d(+a/2.0, +a/2.0, -a/2.0);
        glVertex3d(+a/2.0, +a/2.0, +a/2.0);
        glVertex3d(-a/2.0, +a/2.0, +a/2.0);

        // right
        glColor3d(col[1].x, col[1].y, col[1].z);
        glVertex3d(+a/2.0, -a/2.0, -a/2.0);
        glVertex3d(+a/2.0, -a/2.0, +a/2.0);
        glVertex3d(+a/2.0, +a/2.0, +a/2.0);
        glVertex3d(+a/2.0, +a/2.0, -a/2.0);

        // back
        glColor3d(col[2].x, col[2].y, col[2].z);
        glVertex3d(-a/2.0, -a/2.0, -a/2.0);
        glVertex3d(+a/2.0, -a/2.0, -a/2.0);
        glVertex3d(+a/2.0, -a/2.0, +a/2.0);
        glVertex3d(-a/2.0, -a/2.0, +a/2.0);

        // left
        glColor3d(col[3].x, col[3].y, col[3].z);
        glVertex3d(-a/2.0, -a/2.0, -a/2.0);
        glVertex3d(-a/2.0, -a/2.0, +a/2.0);
        glVertex3d(-a/2.0, +a/2.0, +a/2.0);
        glVertex3d(-a/2.0, +a/2.0, -a/2.0);

        // top
        glColor3d(col[4].x, col[4].y, col[4].z);
        glVertex3d(-a/2.0, -a/2.0, +a/2.0);
        glVertex3d(+a/2.0, -a/2.0, +a/2.0);
        glVertex3d(+a/2.0, +a/2.0, +a/2.0);
        glVertex3d(-a/2.0, +a/2.0, +a/2.0);

        // bottom
        glColor3d(col[5].x, col[5].y, col[5].z);
        glVertex3d(-a/2.0, -a/2.0, -a/2.0);
        glVertex3d(+a/2.0, -a/2.0, -a/2.0);
        glVertex3d(+a/2.0, +a/2.0, -a/2.0);
        glVertex3d(-a/2.0, +a/2.0, -a/2.0);
    }glEnd();
    glPopMatrix();
}

void drawSphere(double rad, point c, point col, int slices, int stacks){
    point points[stacks+1][slices+1];
    for(int i=0; i<=stacks; i++){
        double curH = i*(rad/stacks);
        double curR = sqrt(rad*rad - curH*curH);

        for(int j=0; j<=slices; j++){
            double curA = j*(360.0/slices)*(pi/180.0);
            points[i][j] = point(curR*cos(curA), curR*sin(curA), curH);
        }
    }
    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(c.x, c.y, c.z);

    glBegin(GL_QUADS);
    for(int i=0; i<stacks; i++){
        for(int j=0; j<slices; j++){
            glVertex3d(points[i][j].x,points[i][j].y,points[i][j].z);
            glVertex3d(points[i][j+1].x,points[i][j+1].y,points[i][j+1].z);
            glVertex3d(points[i+1][j+1].x,points[i+1][j+1].y,points[i+1][j+1].z);
            glVertex3d(points[i+1][j].x,points[i+1][j].y,points[i+1][j].z);

            glVertex3d(points[i][j].x,points[i][j].y,-points[i][j].z);
            glVertex3d(points[i][j+1].x,points[i][j+1].y,-points[i][j+1].z);
            glVertex3d(points[i+1][j+1].x,points[i+1][j+1].y,-points[i+1][j+1].z);
            glVertex3d(points[i+1][j].x,points[i+1][j].y,-points[i+1][j].z);
        }
    }
    glEnd();
    glPopMatrix();
}

void drawPartSphere(double angXYL, double angXYH, double angXZL, double angXZH, double rad, point c, point col, int slices, int stacks){
    point points[stacks+1][slices+1];
    double lowH = rad*sin(angXZL*pi/180.0);
    double highH = rad*sin(angXZH*pi/180.0);

    for(int i=0; i<=stacks; i++){
        double curH = lowH + i*( highH-lowH )/stacks;
        double curR = sqrt(rad*rad - curH*curH);

        for(int j=0; j<=slices; j++){
            double curA = (angXYL+j*((angXYH-angXYL)/slices))*(pi/180.0);
            points[i][j] = point(curR*cos(curA), curR*sin(curA), curH);
        }
    }
    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(c.x, c.y, c.z);

    glBegin(GL_QUADS);
    for(int i=0; i<stacks; i++){
        for(int j=0; j<slices; j++){
            glVertex3d(points[i][j].x,points[i][j].y,points[i][j].z);
            glVertex3d(points[i][j+1].x,points[i][j+1].y,points[i][j+1].z);
            glVertex3d(points[i+1][j+1].x,points[i+1][j+1].y,points[i+1][j+1].z);
            glVertex3d(points[i+1][j].x,points[i+1][j].y,points[i+1][j].z);
        }
    }
    glEnd();
    glPopMatrix();
}

void drawCylinder(double h, double r, point strt, point axis, point col, int slices, int stacks){
    point points[stacks+1][slices+1];
    double hStep = h/stacks;
    double angStep = 360.0/slices;

    for(int i=0; i<=stacks; i++){
        double curH = i*hStep;
        for(int j=0; j<=slices; j++){
            double curAng = j*angStep*pi/180.0;
            points[i][j] = point(
                r*cos(curAng), r*sin(curAng), curH
            );
        }
    }
    point rotAxis = crossUnit(point(0,0,1), axis);
    double angg = angleBetween(point(0,0,1), axis);

    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(strt.x, strt.y, strt.z);
    glRotated(angg, rotAxis.x, rotAxis.y, rotAxis.z);
    glBegin(GL_QUADS);

    for(int i=0; i<stacks; i++){
        for(int j=0; j<slices; j++){
            glVertex3d(points[i][j].x,points[i][j].y,points[i][j].z);
            glVertex3d(points[i][j+1].x,points[i][j+1].y,points[i][j+1].z);
            glVertex3d(points[i+1][j+1].x,points[i+1][j+1].y,points[i+1][j+1].z);
            glVertex3d(points[i+1][j].x,points[i+1][j].y,points[i+1][j].z);
        }
    }
    glEnd();
    glPopMatrix();
}

void drawPartCylinder(double angXYL, double angXYH, double h, double r, point strt, point axis, point col, int slices, int stacks){
    point points[stacks+1][slices+1];
    double hStep = h/stacks;
    double angStep = (angXYH-angXYL) / slices;

    for(int i=0; i<=stacks; i++){
        double curH = i*hStep;
        for(int j=0; j<=slices; j++){
            double curAng = (angXYL + j*angStep)*pi/180.0;
            points[i][j] = point(
                r*cos(curAng), r*sin(curAng), curH
            );
        }
    }
    point rotAxis = crossUnit(point(0,0,1), axis);
    double angg = angleBetween(point(0,0,1), axis);

    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(strt.x, strt.y, strt.z);
    glRotated(angg, rotAxis.x, rotAxis.y, rotAxis.z);
    glBegin(GL_QUADS);

    for(int i=0; i<stacks; i++){
        for(int j=0; j<slices; j++){
            glVertex3d(points[i][j].x,points[i][j].y,points[i][j].z);
            glVertex3d(points[i][j+1].x,points[i][j+1].y,points[i][j+1].z);
            glVertex3d(points[i+1][j+1].x,points[i+1][j+1].y,points[i+1][j+1].z);
            glVertex3d(points[i+1][j].x,points[i+1][j].y,points[i+1][j].z);
        }
    }
    glEnd();
    glPopMatrix();
}

void drawLine(point dir, point strt, point col, double len){
    glPushMatrix();
    glColor3d(col.x,col.y,col.z);
    point unitA = unitPoint(dir);
    double l = len/2;
    glBegin(GL_LINES);
        glVertex3d(l*unitA.x+strt.x, l*unitA.y+strt.y, l*unitA.z+strt.z);
        glVertex3d(-l*unitA.x+strt.x, -l*unitA.y+strt.y, -l*unitA.z+strt.z);
    glEnd();
    glPopMatrix();
}




point unitPoint(point a){
    double l = sqrt(a.x*a.x + a.y*a.y + a.z*a.z);
    if(fabs(l) < EPS) l = 1.0;
    return point(a.x/l, a.y/l, a.z/l);
}

point crossUnit(point a, point b){
    return unitPoint(
        point(
            a.y*b.z-a.z*b.y,
            -(a.x*b.z-a.z*b.x),
            a.x*b.y-a.y*b.x
    ));
}

point rotateVec(double angle, point a, point a_t){
    angle = angle*pi/180.0;
    return point(
        a.x*cos(angle)+a_t.x*sin(angle),
        a.y*cos(angle)+a_t.y*sin(angle),
        a.z*cos(angle)+a_t.z*sin(angle)
    );
}

point rotateVec3d(double angle, point vec, point wrt){
    point temp = crossUnit(wrt, vec);
    point temp1 = crossUnit(temp, wrt);
    point rotProj = rotateVec(angle, temp1, temp);
    double angBet = 90 - angleBetween(vec, wrt);
    point ret = rotateVec(angBet, rotProj, wrt);

    return ret;
}

double angleBetween(point a, point b){
    double cp = (a.x*b.x + a.y*b.y + a.z*b.z);
    cp /= sqrt(a.x*a.x + a.y*a.y + a.z*a.z) * sqrt(b.x*b.x + b.y*b.y + b.z*b.z);
    return 180.0/pi*acos(cp);
}

point toPoint(point strt, point dir, double len){
    point unitDir = unitPoint(dir);
    return point(
        strt.x+len*unitDir.x, strt.y+len*unitDir.y, strt.z+len*unitDir.z
    );
}


