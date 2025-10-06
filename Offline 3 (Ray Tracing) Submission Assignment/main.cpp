
#include <stdio.h>
#include <vector>
#include <string.h>
#include <fstream>
#include <math.h>
#include <stdlib.h>
#include <string>

#include <windows.h>
#include <GL/glut.h>

using namespace std;


#include "1705041_classes.h"
#include "1705041_classes.cpp"
#include "bitmap_image.hpp"

#define pi (2*acos(-0.0))
#define EPS 1e-8




// Global variables

char *scene_file = "scene.txt";
char *object_log_file = "object_log.txt";

extern int rec_level;
int pix_dimenx;
int pix_dimeny;
int obj_cnt;
int pointLight_cnt;
int spotLight_cnt;

double floorWidth;
double tileWidth;

point **buffer;
int cnt = 1;



extern double epsilon;

extern int floorShine;
extern double floorCo[4];



extern vector<Light *> lights;
extern vector<Object *> objects;

//  Global Opengl Variables

double screenWidth;
double screenHeight;

double fovy;
double aspect;
double zNear;
double zFar;

bool drawGrid;
bool drawAxes;
bool draw3dGrid;

double step;
double angleStep;
double incStep;

point cameraLoc;
point cameraUp;
point cameraLook;













void loadData();
void printData(ostream &os);
void declareVariables();

extern void capture();
void intersect();
void calcNearFar(ray *r, double *Near, double *Far);

void test();
void dumpImage(const char *filename);
void freeBuffers();
void clearObjects();



//  openGL functions

void keyboardListener(unsigned char key, int x, int y);
void specialKeyListener(int key, int x, int y);
void mouseListener(int button, int state, int x, int y);

void display();
void animate();
void init();
int mainFunc(int argc, char **argv);







int main(int argc, char **argv){

    declareVariables();
    loadData();

    // ofstream out;
    // out.open(object_log_file);
    // printData(out);
    // out.close();

    mainFunc(argc, argv);

    clearObjects();
    freeBuffers();
    return 0;
}








void capture(){
    printf("Capture command!\n");

    for(int i=0; i<pix_dimeny; i++){
        for(int j=0; j<pix_dimenx; j++){
            buffer[i][j] = point(0,0,0);
        }
    }


    point cameraRight = point::crossUnit(cameraLook, cameraUp);
    
    double planeDistance = (screenHeight/2.0) / tan(fovy/2.0 * pi/180.0);
    point topleft = cameraLoc + cameraLook*planeDistance 
                    - cameraRight*screenWidth/2.0 
                    + cameraUp*screenHeight/2.0;
    
    double dx = screenWidth/pix_dimenx;
    double dy= screenHeight/pix_dimeny;

    // Choose middle of the grid cell
    topleft = topleft + cameraRight*(0.5*dx) - cameraUp*(0.5*dy);
    int nearest;
    double tMin;
    double tNear, tFar;

    for(int i=0; i<pix_dimeny; i++){
        for(int j=0; j<pix_dimenx; j++){
            point pix = topleft + cameraRight*(j*dx) - cameraUp*(i*dy);
            tMin = 1e9;
            nearest = -1;

            point *col = new point(0,0,0);
            ray *castRay = new ray(cameraLoc, pix - cameraLoc, point(0,0,0));
            calcNearFar(castRay, &tNear, &tFar);

            for(int k=0; k<objects.size(); k++){
                double ret = objects[k]->intersect(castRay, col, 0);        //  color determine na kore tmin
                if(ret < 0) continue;
                else if(ret < tNear || ret > tFar) continue;

                if(ret < tMin){
                    tMin = ret;
                    nearest = k;
                }
            }
            if(nearest != -1){
                objects[nearest]->intersect(castRay, col, 1);       
                buffer[i][j] = *col;
            }
        }
    }

    printf("Calculation done\n");

    string filename = "Output_1" + to_string(cnt++) + ".bmp";
    dumpImage(filename.c_str());
    printf("Capture done!\n\n");
}

void calcNearFar(ray *r, double *Near, double *Far){
    double ang = point::angleBetween(cameraLook, r->dir);    
    *Near = zNear / cos(ang*pi/180.0);
    *Far = zFar / cos(ang*pi/180.0);
}






void test(){

    // Object *floor = objects[objects.size()-1];
    // for(int x=-500; x<=500; x += 15){
    //     for(int y=-500; y<=500; y += 15){
    //         point p = point(x,y,0);
    //         p.print(cout);
    //         cout << " color -> ";
            
    //         floor->getColorAt(p).print(cout);
    //         cout << endl;
    //     }
    // }

    //  General test
    // ray rays[2];
    // rays[0] = ray(point(24,16,0), point(-34,-47,20), point(0,0,0));
    // // rays[0] = ray(point(64.48, 29.12, 0), point(-80.86,-43.93,16.18), point(0,0,0));
    // // rays[1] = ray(point(64.48, 29.12, 0), point(-64.48,-29.12,40), point(0,0,0));
    
    // double t;
    // point p;

    // for(int i=0; i<1; i++){
    //     ray r = rays[i];
    //     t = objects[0]->intersect(&r, new point(0,0,0), 0);

    //     printf("Ray: \n");
    //     r.print(cout);
    
    //     printf("t = %lf\n", t);
    //     p = r.strt + point::unitPoint(r.dir) * t;
    //     p.print(cout);
    //     printf("\n\n");
    // }

    //  floor test

    // ray rays[3];
    // rays[0] = ray(point(50,50,50), point(10,-20,-20), point(0,0,0));
    // rays[1] = ray(point(50,50,50), point(1,1,1), point(0,0,0));
    // rays[2] = ray(point(50,50,50), point(10,20,0), point(0,0,0));
    
    // double t;
    // point p;

    // for(int i=0; i<3; i++){
    //     ray r = rays[i];
    //     t = objects[objects.size()-1]->intersect(&r, new point(0,0,0), 0);

    //     printf("Ray: \n");
    //     r.print(cout);
    
    //     printf("t = %lf\n", t);
    //     p = r.strt + point::unitPoint(r.dir) * t;
    //     p.print(cout);
    //     printf("\n\n");
    // }

    //  Rectange test

    // ray rays[2];
    // // rays[0] = ray(point(76,-85,10), point(-21,105,10), point(0,0,0));
    // // rays[1] = ray(point(76,-85,10), point(64,45,10), point(0,0,0));
    // rays[0] = ray(point(76,-85,10), point(21,-105,-10), point(0,0,0));
    // rays[1] = ray(point(76,-85,10), point(-64,-45,-10), point(0,0,0));
    
    // double t;
    // point p;

    // for(int i=0; i<2; i++){
    //     ray r = rays[i];
    //     t = objects[0]->intersect(&r, new point(0,0,0), 0);

    //     printf("Ray: \n");
    //     r.print(cout);
    
    //     printf("t = %lf\n", t);
    //     p = r.strt + point::unitPoint(r.dir) * t;
    //     p.print(cout);
    //     printf("\n\n");
    // }

    //  Triangle test

    // ray rays[2];
    // rays[0] = ray(point(120, 40, 0), point(-60,5,24), point(0,0,0));
    // rays[1] = ray(point(120, 40, 0), point(-112,-33,5), point(0,0,0));
    // // rays[0] = ray(point(120, 40, 0), point(60,-5,-24), point(0,0,0));
    // // rays[1] = ray(point(120, 40, 0), point(112,33,-5), point(0,0,0));
    
    // double t;
    // point p;

    // for(int i=0; i<2; i++){
    //     ray r = rays[i];
    //     t = objects[0]->intersect(&r, new point(0,0,0), 0);

    //     printf("Ray: \n");
    //     r.print(cout);
    
    //     printf("t = %lf\n", t);
    //     p = r.strt + point::unitPoint(r.dir) * t;
    //     p.print(cout);
    //     printf("\n\n");
    // }

    //  SPHERE TEST

    // ray rays[3];
    // rays[0] = ray(point(70,70,70), point(-30,-70,-60), point(0,0,0));
    // rays[1] = ray(point(70,70,70), point(-30,-70,-50), point(0,0,0));
    // rays[2] = ray(point(70,70,70), point(-30,-70,-40), point(0,0,0));
    // rays[0] = ray(point(70,70,70), point(30,70,60), point(0,0,0));
    // rays[1] = ray(point(70,70,70), point(30,70,50), point(0,0,0));
    // rays[2] = ray(point(70,70,70), point(30,70,40), point(0,0,0));

    // double t;
    // point p;

    // for(int i=0; i<3; i++){
    //     ray r = rays[i];
    //     t = objects[0]->intersect(&r, new point(0,0,0), 0);

    //     printf("Ray: \n");
    //     r.print(cout);
    
    //     printf("t = %lf\n", t);
    //     p = r.strt + point::unitPoint(r.dir) * t;
    //     p.print(cout);
    //     printf("\n\n");
    // }
}

void dumpImage(const char *filename){
    bitmap_image image(pix_dimenx, pix_dimeny);

    for(int i=0;i<pix_dimeny;i++){
        for(int j=0;j<pix_dimenx;j++){
            point f = buffer[i][j];
            image.set_pixel(j,i,                                 //(int)(0.847155*255.0),(int)(0.847155*255.0),(int)(0.847155*255.0)
                            (int) (f.x*255.0),
                            (int) (f.y*255.0),
                            (int) (f.z*255.0)
                            );
        }
    }
    image.save_image(filename);;
}

void freeBuffers(){
    for(int i=0; i<pix_dimeny; i++) delete[] buffer[i];
    delete[] buffer;
}

void clearObjects(){
    
    for(int i=0; i<objects.size(); i++) delete objects[i];
    objects.clear();
    
    for(int i=0; i<lights.size(); i++) delete lights[i];
    lights.clear();
}




void declareVariables(){
    
    epsilon = 0.0000001;
    floorShine = 15;
    floorCo[0] = 0.5;       //  ambient
    floorCo[1] = 0.5;       //  diffuse
    floorCo[2] = 0.5;       //  specular
    floorCo[3] = 0.5;       //  reflect

    screenHeight = 500;
    screenWidth = 500;

    fovy = 80;
    aspect = 1;
    zNear = 1;
    zFar = 1000;

    floorWidth = 1000;
    tileWidth = 20;

    drawGrid = false;
    drawAxes = true;
    draw3dGrid = false;

    step = 3.0;
    angleStep = 2.5;
    incStep = 4.0;

    cameraLoc = point(140, 140, 100);
    cameraUp = point::unitPoint( point(-1.0/sqrt(3), -1.0/sqrt(3), -1.0/sqrt(3)+3) );
    cameraLook = point::unitPoint( point(-1.0/sqrt(3), -1.0/sqrt(3), -1.0/sqrt(3)) );
}

void loadData(){

    freopen("scene.txt", "r", stdin);

    scanf("%d", &rec_level);
    scanf("%d", &pix_dimenx);
    scanf("%d", &obj_cnt);

    pix_dimeny = pix_dimenx;
    buffer = new point*[pix_dimeny];
    for(int i=0; i<pix_dimeny; i++) buffer[i] = new point[pix_dimenx];

    for(int i=0; i<obj_cnt; i++){
        char type[10];
        scanf("%s", type);

        if(strcmp(type, "sphere") == 0){
            point c;
            scanf("%lf %lf %lf", &c.x, &c.y, &c.z);

            double r;
            scanf("%lf", &r);

            point col;
            scanf("%lf %lf %lf", &col.x, &col.y, &col.z);

            double coEfficients[4];
            scanf("%lf %lf %lf %lf", &coEfficients[0], &coEfficients[1], &coEfficients[2], &coEfficients[3]);

            int shine;
            scanf("%d", &shine);

            objects.push_back(new Sphere(c, r, col, coEfficients, shine));
        }
        else if(strcmp(type, "triangle") == 0){
            point v[3];
            for(int j=0; j<3; j++){
                scanf("%lf %lf %lf", &v[j].x, &v[j].y, &v[j].z);
            }

            point col;
            scanf("%lf %lf %lf", &col.x, &col.y, &col.z);

            double coEfficients[4];
            scanf("%lf %lf %lf %lf", &coEfficients[0], &coEfficients[1], &coEfficients[2], &coEfficients[3]);

            int shine;
            scanf("%d", &shine);

            objects.push_back(new Triangle(v, col, coEfficients, shine));
        }
        else if(strcmp(type, "rectangle") == 0){
            point v[4];
            for(int j=0; j<4; j++){
                scanf("%lf %lf %lf", &v[j].x, &v[j].y, &v[j].z);
            }

            point col;
            scanf("%lf %lf %lf", &col.x, &col.y, &col.z);

            double coEfficients[4];
            scanf("%lf %lf %lf %lf", &coEfficients[0], &coEfficients[1], &coEfficients[2], &coEfficients[3]);

            int shine;
            scanf("%d", &shine);

            objects.push_back(new RectangleC(v, col, coEfficients, shine));
        }
        else if(strcmp(type, "general") == 0){
            double eqn_coEfficients[10];
            for(int j=0; j<10; j++){
                scanf("%lf", &eqn_coEfficients[j]);
            }

            point ref;
            scanf("%lf %lf %lf", &ref.x, &ref.y, &ref.z);

            double length, width, height;
            scanf("%lf %lf %lf", &length, &width, &height);

            point col;
            scanf("%lf %lf %lf", &col.x, &col.y, &col.z);

            double coEfficients[4];
            scanf("%lf %lf %lf %lf", &coEfficients[0], &coEfficients[1], &coEfficients[2], &coEfficients[3]);

            int shine;
            scanf("%d", &shine);

            objects.push_back(new General(eqn_coEfficients, ref, length, width, height, col, coEfficients, shine));
        }
        else if(strcmp(type, "prism") == 0){
            point v1[3];
            for(int j=0; j<3; j++){
                scanf("%lf %lf %lf", &v1[j].x, &v1[j].y, &v1[j].z);
            }

            double dist;
            scanf("%lf", &dist);

            point col;
            scanf("%lf %lf %lf", &col.x, &col.y, &col.z);

            double coEfficients[5];
            scanf("%lf %lf %lf %lf %lf", &coEfficients[0], &coEfficients[1], &coEfficients[2], &coEfficients[3], &coEfficients[4]);

            double ref_coEfficients[7];
            for(int j=0; j<7; j++){
                scanf("%lf", &ref_coEfficients[j]);
            }

            int shine;
            scanf("%d", &shine);

            Prism *pp = new Prism(v1, dist, col, coEfficients, ref_coEfficients, shine);
            objects.push_back(pp);
        }
    }
    objects.push_back(new Floor(floorWidth, tileWidth));

    scanf("%d", &pointLight_cnt);
    for(int i=0; i<pointLight_cnt; i++){
        point p;
        scanf("%lf %lf %lf", &p.x, &p.y, &p.z);
        point c;
        scanf("%lf %lf %lf", &c.x, &c.y, &c.z);
        lights.push_back(new PointLight(p, c));
    }

    scanf("%d", &spotLight_cnt);
    for(int i=0; i<spotLight_cnt; i++){
        point p;
        scanf("%lf %lf %lf", &p.x, &p.y, &p.z);
        point c;
        scanf("%lf %lf %lf", &c.x, &c.y, &c.z);
        point d;
        scanf("%lf %lf %lf", &d.x, &d.y, &d.z);
        double cutoff;
        scanf("%lf", &cutoff);
        lights.push_back(new SpotLight(p, c, d, cutoff));
    }
}

void printData(ostream &os){
    os << "rec_level: " <<  rec_level << "\n";
    os << "pix_dimen: (" <<  pix_dimenx << ", " << pix_dimeny << ")\n";
    os << "obj_cnt: " <<  obj_cnt << "\n";

    for(int i=0; i<objects.size(); i++){
        objects[i]->print(os);
        os << "\n";
    }

    os << "pointLight_cnt: " << pointLight_cnt << "\n";
    os << "spotLight_cnt: " << spotLight_cnt << "\n";

    for(int i=0; i<lights.size(); i++){
        lights[i]->print(os);
        os << "\n";
    }
}








//  OPENGL RUN FUNCTIONS

int mainFunc(int argc, char **argv){
    glutInit(&argc, argv);
    glutInitWindowSize(screenWidth, screenHeight);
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


/**
 * @brief Keyboard operations
 * 
 * @param key 
 * @param x 
 * @param y 
 * 
 * @code x
 *      draws or undraws axes
 * @code g
 *      draws or undraws grid
 * @code G
 *      draws or undraws grid planes
 * @code l
 *      looks back
 * @code 1
 *     moves look direction left
 * @code 2
 *     moves look direction right
 * @code 3
 *     moves look direction up   
 * @code 4
 *     moves look direction down
 * @code 5
 *     rotates up-right by negative angle
 * @code 6
 *     rotates up-right by positive angle
 * @code 7
 *     looks up-left
 * @code 8
 *     looks up-right
 * @code 9
 *     looks down-left
 * @code 0
 *     looks down-right
 * @code -
 *      rotate XY axis left
 * @code +
 *      rotate XY axis right
 * 
 */

void keyboardListener(unsigned char key, int x, int y){
    point cameraRight = point::crossUnit(cameraLook, cameraUp);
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

        case 'l':
            cameraLook = -cameraLook;
            break;
        case '1':
            cameraLook = point::rotateVec(-angleStep, cameraLook, cameraRight);
            break;
        case '2':
            cameraLook = point::rotateVec(+angleStep, cameraLook, cameraRight);
            break;
        case '3':
            cameraLook = point::rotateVec(angleStep, cameraLook, cameraUp);
            cameraUp = point::rotateVec(angleStep, cameraUp, prevCameraLook);
            break;
        case '4':
            cameraLook = point::rotateVec(-angleStep, cameraLook, cameraUp);
            cameraUp = point::rotateVec(-angleStep, cameraUp, prevCameraLook);
            break;
        case '5':
            cameraUp = point::rotateVec(-angleStep, cameraUp, -cameraRight);
            break;
        case '6':
            cameraUp = point::rotateVec(+angleStep, cameraUp, -cameraRight);
            break;
        case '7':
            cameraLook = point::rotateVec(angleStep, cameraLook, cameraUp);
            cameraUp = point::rotateVec(angleStep, cameraUp, prevCameraLook);
            cameraLook = point::rotateVec(angleStep, cameraLook, -cameraRight);
            break;
        case '8':
            cameraLook = point::rotateVec(angleStep, cameraLook, cameraUp);
            cameraUp = point::rotateVec(angleStep, cameraUp, prevCameraLook);
            cameraLook = point::rotateVec(angleStep, cameraLook, cameraRight);
            break;
        case '9':
            cameraLook = point::rotateVec(-angleStep, cameraLook, cameraUp);
            cameraUp = point::rotateVec(-angleStep, cameraUp, prevCameraLook);
            cameraLook = point::rotateVec(angleStep, cameraLook, -cameraRight);
            break;
        case '0':
            cameraLook = point::rotateVec(-angleStep, cameraLook, cameraUp);
            cameraUp = point::rotateVec(-angleStep, cameraUp, prevCameraLook);
            cameraLook = point::rotateVec(angleStep, cameraLook, cameraRight);
            break;
        case '-':
            temp = point::rotateVec(-angleStep, point(1,0,0), point(0,1,0)); 

            cameraLoc = point(cameraLoc.x*cos(-angleStep*pi/180)+cameraLoc.y*sin(-angleStep*pi/180),
                              -cameraLoc.x*sin(-angleStep*pi/180)+cameraLoc.y*cos(-angleStep*pi/180), cameraLoc.z);
            cameraLook = point(cameraLook.x*cos(-angleStep*pi/180)+cameraLook.y*sin(-angleStep*pi/180),
                              -cameraLook.x*sin(-angleStep*pi/180)+cameraLook.y*cos(-angleStep*pi/180), cameraLook.z);
            cameraUp = point(cameraUp.x*cos(-angleStep*pi/180)+cameraUp.y*sin(-angleStep*pi/180),
                              -cameraUp.x*sin(-angleStep*pi/180)+cameraUp.y*cos(-angleStep*pi/180), cameraUp.z);
            break;
        case '+':
            temp = point::rotateVec(angleStep, point(1,0,0), point(0,1,0)); 

            cameraLoc = point(cameraLoc.x*cos(angleStep*pi/180)+cameraLoc.y*sin(angleStep*pi/180),
                              -cameraLoc.x*sin(angleStep*pi/180)+cameraLoc.y*cos(angleStep*pi/180), cameraLoc.z);
            cameraLook = point(cameraLook.x*cos(angleStep*pi/180)+cameraLook.y*sin(angleStep*pi/180),
                              -cameraLook.x*sin(angleStep*pi/180)+cameraLook.y*cos(angleStep*pi/180), cameraLook.z);
            cameraUp = point(cameraUp.x*cos(angleStep*pi/180)+cameraUp.y*sin(angleStep*pi/180),
                              -cameraUp.x*sin(angleStep*pi/180)+cameraUp.y*cos(angleStep*pi/180), cameraUp.z);
            break;
        case 'C':
            capture();
            break;


        

        case 'w':
            break;
        case 's':
            break;
        case 'd':
            break;
        case 'a':  
            break;
        
        default:
            break;
    }
}


/**
 * @brief Keyboard operations
 * 
 * @param key 
 * @param x 
 * @param y 
 * 
 * @code PU
 *      moves camera up
 * @code PD
 *      moves camera down
 * @code down
 *      moves camera back
 * @code up
 *      moves camera forward
 * @code right
 *     moves camera right
 * @code left
 *    moves camera left 
 */

void specialKeyListener(int key, int x, int y){
    point cameraRight = point::crossUnit(cameraLook, cameraUp);
    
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
    switch(button){
        case GLUT_LEFT_BUTTON:
            break;
        case GLUT_RIGHT_BUTTON:
            //........
            break;
        case GLUT_MIDDLE_BUTTON:
            //........
            break;
        default:
            break;
    }
}



/**
 * @brief Animates scene
 * 
 */

void animate(){
    glutPostRedisplay();
}




/**
 * @brief Display function
 * 
 */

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

    for(int i=0; i<objects.size(); i++){
        objects[i]->draw();
    }
    for(int i=0; i<lights.size(); i++){
        lights[i]->draw();
    }

    glutSwapBuffers();
}



/**
 * @brief Initializes opengl
 * 
 */

void init(){
    glClearColor(0, 0, 0, 0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(fovy, aspect, zNear, zFar);
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_DEPTH_TEST);
}
