#ifndef _STAGE_4_CPP_
#define _STAGE_4_CPP_

#include <stdio.h>
using namespace std;

#include "headers/point.h"
#include "headers/point.cpp"
#include "headers/matrix.h"
#include "headers/matrix.cpp"
#include "headers/triangle.h"
#include "headers/triangle.cpp"

#include "headers/bitmap_image.hpp"


FILE *stage_3_fp;
FILE *z_buffer_fp;

vector<Triangle> triangles;
double dx, dy, Top_Y, Left_X;

int scr_W, scr_H;
double x_left, x_right;
double y_bottom, y_top;
double z_rear, z_front;

double **zBuffer;
Point **frameBuffer;

void initiate();
void fillBuffers();
void dumpImage();
void freeBuffers();


double getMaxY(Triangle t);
double getMinY(Triangle t);
double getMaxX(Triangle t, double y);
double getMinX(Triangle t, double y);



doStageFour(char *stage_3_path, char *z_buffer_path, double screenWidth, double screenHeight,
            double xLeft, double xRight, double yBottom, double yTop, double zFront, double zRear){

    stage_3_fp = fopen(stage_3_path, "r");
    z_buffer_fp = fopen(z_buffer_path, "w");
    srand(time(0));

    scr_H = screenHeight;
    scr_W = screenWidth;
    x_left = xLeft;
    x_right = xRight;
    y_bottom = yBottom;
    y_top = yTop;
    z_front = zFront;
    z_rear = zRear;

    dx = (xRight - xLeft) / screenWidth;
    dy = (yTop - yBottom) / screenHeight;
    Top_Y = yTop - dy/2;
    Left_X = xLeft + dx/2;

    double x,y,z;
    Point A, B, C;

    while(fscanf(stage_1_fp, "%lf %lf %lf", &x, &y, &z) != EOF){
        A = Point(x,y,z);

        fscanf(stage_1_fp, "%lf %lf %lf", &x, &y, &z);
        B = Point(x,y,z);

        fscanf(stage_1_fp, "%lf %lf %lf", &x, &y, &z);
        C = Point(x,y,z);

        triangles.push_back(Triangle(A, B, C));
    }

    initiate();
    fillBuffers();
    dumpImage();
    freeBuffers();

    fclose(stage_3_fp);
    fclose(z_buffer_fp);
}


void initiate(){
    zBuffer = new double*[scr_H];
    frameBuffer = new Point*[scr_H];

    for(int i=0; i<scr_H; i++){
        zBuffer[i] = new double[scr_W];
        frameBuffer[i] = new Point[scr_W];

        for(int j=0; j<scr_W; j++){
            zBuffer[i][j] = z_rear;
            frameBuffer[i][j] = Point(0,0,0);
        }
    }
}

void fillBuffers(){
    for(int i=0; i<triangles.size(); i++){
        Triangle t = triangles[i];
        Point color = Point(rand() % 255, rand() % 255, rand() % 255);

        double maxY = getMaxY(t);
        double minY = getMinY(t);
        if(maxY < y_bottom || minY > y_top) continue;       //  Y diye baire

        int row_min, row_max;
        row_min = max(0, (int) round( (Top_Y - maxY)/dy ));
        row_max = min(scr_H, (int) round( (Top_Y - minY)/dy ));

        //  Equation ax + by + cz = d
        Point BA = t.getA()-t.getB(), BC = t.getC()-t.getB();
        Point crs = Point::crossMultiply(BA, BC);
        double A, B, C, D;

        D = Point::dotMultiply(t.getB(), crs);
        A = crs.getX();
        B = crs.getY();
        C = crs.getZ();

        for(int r=row_min; r<=row_max; r++){
            double y = Top_Y - r*dy;

            double maxX = getMaxX(t, y);
            double minX = getMinX(t, y);
            if(maxX < x_left || minX > x_right) continue;       //  X diye baire

            int col_min, col_max;
            col_min = max(0, (int) round( (minX - Left_X)/dx ));
            col_max = min(scr_W, (int) round( (maxX - Left_X)/dx ));

            double z_minX;
            double x_min = Left_X + col_min*dx;

            z_minX = (D - (A*x_min + B*y)) / C;

            for(int c=col_min; c<=col_max; c++){
                double z;
                z = z_minX - (A/C)*dx*(c-col_min);
                if(z > z_front && z < zBuffer[r][c]){
                    zBuffer[r][c] = z;
                    frameBuffer[r][c] = color;
                }
            }
        }
    }
    //  print in file
    for(int i=0; i<scr_H; i++){
        for(int j=0; j<scr_W; j++) {
            if(zBuffer[i][j] < z_rear) fprintf(z_buffer_fp, "%0.6lf\t", zBuffer[i][j]);
        }
        fprintf(z_buffer_fp, "\n");
    }
}

void dumpImage(){
    bitmap_image image(scr_W,scr_H);

    for(int i=0;i<scr_H;i++){
        for(int j=0;j<scr_W;j++){
            Point f = frameBuffer[i][j];
            image.set_pixel(j,i,
                            (int) f.getX(),
                            (int) f.getY(),
                            (int) f.getZ()
                            );
        }
    }
    image.save_image("out.bmp");;
}

void freeBuffers(){
    for(int i=0; i<scr_H; i++){
        delete[] zBuffer[i];
        delete[] frameBuffer[i];
    }
    delete[] zBuffer;
    delete[] frameBuffer;

}







double getMaxY(Triangle t){
    double maxY = y_bottom-1;

    maxY = max(maxY, t.getA().getY());
    maxY = max(maxY, t.getB().getY());
    maxY = max(maxY, t.getC().getY());
    maxY = min(y_top, maxY);

    return maxY;
}

double getMinY(Triangle t){
    double minY = y_top+1;

    minY = min(minY, t.getA().getY());
    minY = min(minY, t.getB().getY());
    minY = min(minY, t.getC().getY());
    minY = max(y_bottom, minY);

    return minY;
}

double getMaxX(Triangle t, double y){
    Point A = t.getA(), B = t.getB(), C = t.getC();
    Point AB = B-A, BC = C-B, CA = A-C;

    double x_ab, x_bc, x_ca;

    //  AB
    if( (y>A.getY() && y>B.getY()) || (y<A.getY() && y<B.getY()) ) x_ab = x_left-1;        //  Do not intersect
    else if(fabs(AB.getY()) < EPS) x_ab = max(A.getX(), B.getX());                          //  Parallel to y
    else x_ab = B.getX() - (B.getY()-y)*AB.getX()/AB.getY();

    //  BC
    if( (y>B.getY() && y>C.getY()) || (y<B.getY() && y<C.getY()) ) x_bc = x_left-1;        //  Do not intersect
    else if(fabs(BC.getY()) < EPS) x_bc = max(C.getX(), B.getX());                          //  Parallel to y
    else x_bc = C.getX() - (C.getY()-y)*BC.getX()/BC.getY();

    //  CA
    if( (y>A.getY() && y>C.getY()) || (y<A.getY() && y<C.getY()) ) x_ca = x_left-1;        //  Do not intersect
    else if(fabs(CA.getY()) < EPS) x_ca = max(A.getX(), C.getX());                          //  Parallel to y
    else x_ca = A.getX() - (A.getY()-y)*CA.getX()/CA.getY();

    double maxX = x_left-1;
    maxX = max(maxX, x_ab);
    maxX = max(maxX, x_bc);
    maxX = max(maxX, x_ca);
    maxX = min(x_right, maxX);

    return maxX;
}

double getMinX(Triangle t, double y){
    Point A = t.getA(), B = t.getB(), C = t.getC();
    Point AB = B-A, BC = C-B, CA = A-C;

    double x_ab, x_bc, x_ca;

    //  AB
    if( (y>A.getY() && y>B.getY()) || (y<A.getY() && y<B.getY()) ) x_ab = x_right+1;        //  Do not intersect
    else if(fabs(AB.getY()) < EPS) x_ab = min(A.getX(), B.getX());                          //  Parallel to y
    else x_ab = B.getX() - (B.getY()-y)*AB.getX()/AB.getY();

    //  BC
    if( (y>B.getY() && y>C.getY()) || (y<B.getY() && y<C.getY()) ) x_bc = x_right+1;        //  Do not intersect
    else if(fabs(BC.getY()) < EPS) x_bc = min(C.getX(), B.getX());                          //  Parallel to y
    else x_bc = C.getX() - (C.getY()-y)*BC.getX()/BC.getY();

    //  CA
    if( (y>A.getY() && y>C.getY()) || (y<A.getY() && y<C.getY()) ) x_ca = x_right+1;        //  Do not intersect
    else if(fabs(CA.getY()) < EPS) x_ca = min(A.getX(), C.getX());                          //  Parallel to y
    else x_ca = A.getX() - (A.getY()-y)*CA.getX()/CA.getY();

    double minX = x_right+1;
    minX = min(minX, x_ab);
    minX = min(minX, x_bc);
    minX = min(minX, x_ca);
    minX = max(x_left, minX);

    return minX;
}

#endif
