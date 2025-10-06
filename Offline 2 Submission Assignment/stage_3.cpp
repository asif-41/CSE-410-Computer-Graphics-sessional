#ifndef _STAGE_3_CPP_
#define _STAGE_3_CPP_

#include <stdio.h>
using namespace std;

#include "headers/point.h"
#include "headers/point.cpp"
#include "headers/matrix.h"
#include "headers/matrix.cpp"


void doStageThree(char *stage_2_path, char *stage_3_path, double fovY, double aspectRatio, double near, double far){

    FILE *stage_2_fp = fopen(stage_2_path, "r");
    FILE *stage_3_fp = fopen(stage_3_path, "w");

    double x,y,z;
    Point A, B, C;

    double fovX = fovY * aspectRatio;
    double t = near * tan(fovY/2.0 * acos(-1.0)/180.0);
    double r = near * tan(fovX/2.0 * acos(-1.0)/180.0);

    Matrix cur_matrix = Matrix::getIdentity(4);
    cur_matrix.setVal(0,0, near/r);
    cur_matrix.setVal(1,1, near/t);
    cur_matrix.setVal(2,2, -(far+near)/(far-near));
    cur_matrix.setVal(2,3, -(2.0*far*near)/(far-near));
    cur_matrix.setVal(3,2, -1.0);
    cur_matrix.setVal(3,3, 0);

    Matrix temp;

    while(fscanf(stage_1_fp, "%lf %lf %lf", &x, &y, &z) != EOF){
        A = Point(x,y,z);

        fscanf(stage_1_fp, "%lf %lf %lf", &x, &y, &z);
        B = Point(x,y,z);

        fscanf(stage_1_fp, "%lf %lf %lf", &x, &y, &z);
        C = Point(x,y,z);

        temp = Matrix::copyPoint(A);
        temp = cur_matrix * temp;
        temp.normalize(3, 0);
        fprintf(stage_3_fp, "%.7lf %.7lf %.7lf\n", temp.getVal(0,0), temp.getVal(1,0), temp.getVal(2,0));

        temp = Matrix::copyPoint(B);
        temp = cur_matrix * temp;
        temp.normalize(3, 0);
        fprintf(stage_3_fp, "%.7lf %.7lf %.7lf\n", temp.getVal(0,0), temp.getVal(1,0), temp.getVal(2,0));

        temp = Matrix::copyPoint(C);
        temp = cur_matrix * temp;
        temp.normalize(3, 0);
        fprintf(stage_3_fp, "%.7lf %.7lf %.7lf\n", temp.getVal(0,0), temp.getVal(1,0), temp.getVal(2,0));

        fprintf(stage_3_fp, "\n");
    }

    fclose(stage_2_fp);
    fclose(stage_3_fp);
}


#endif
