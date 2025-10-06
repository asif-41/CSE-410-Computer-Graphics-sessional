#ifndef _STAGE_2_CPP_
#define _STAGE_2_CPP_

#include <stdio.h>
using namespace std;

#include "headers/point.h"
#include "headers/point.cpp"
#include "headers/matrix.h"
#include "headers/matrix.cpp"


void doStageTwo(char *stg_1_fp, char *stg_2_fp, Point look, Point up, Point right, Point eye){

    FILE *stage_1_fp = fopen(stg_1_fp, "r");
    FILE *stage_2_fp = fopen(stg_2_fp, "w");

    double x,y,z;
    Point A, B, C;

    Matrix cur_matrix = Matrix::getIdentity(4);
    cur_matrix.copyPointToColumn(3, -eye);

    Matrix temp = Matrix::getIdentity(4);
    temp.copyPointToRow(0, right);
    temp.copyPointToRow(1, up);
    temp.copyPointToRow(2, -look);

    cur_matrix = cur_matrix * temp;

    while(fscanf(stage_1_fp, "%lf %lf %lf", &x, &y, &z) != EOF){
        A = Point(x,y,z);

        fscanf(stage_1_fp, "%lf %lf %lf", &x, &y, &z);
        B = Point(x,y,z);

        fscanf(stage_1_fp, "%lf %lf %lf", &x, &y, &z);
        C = Point(x,y,z);

        temp = Matrix::copyPoint(A);
        temp = cur_matrix * temp;
        temp.normalize(3, 0);
        fprintf(stage_2_fp, "%.7lf %.7lf %.7lf\n", temp.getVal(0,0), temp.getVal(1,0), temp.getVal(2,0));

        temp = Matrix::copyPoint(B);
        temp = cur_matrix * temp;
        temp.normalize(3, 0);
        fprintf(stage_2_fp, "%.7lf %.7lf %.7lf\n", temp.getVal(0,0), temp.getVal(1,0), temp.getVal(2,0));

        temp = Matrix::copyPoint(C);
        temp = cur_matrix * temp;
        temp.normalize(3, 0);
        fprintf(stage_2_fp, "%.7lf %.7lf %.7lf\n", temp.getVal(0,0), temp.getVal(1,0), temp.getVal(2,0));

        fprintf(stage_2_fp, "\n");
    }

    fclose(stage_1_fp);
    fclose(stage_2_fp);
}


#endif
