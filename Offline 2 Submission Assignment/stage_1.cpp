#ifndef _STAGE_1_CPP_
#define _STAGE_1_CPP_

#include <stdio.h>
#include <vector>
using namespace std;

#include "headers/point.h"
#include "headers/point.cpp"
#include "headers/matrix.h"
#include "headers/matrix.cpp"

#include "headers/triangle.h"
#include "headers/triangle.cpp"

#include "headers/cmd.h"


FILE *stage_1_fp;

Matrix cur_matrix;
vector<Matrix> matrixStack;

void handleTriangle(CMD c);
void handleTranslate(CMD c);
void handleScale(CMD c);
void handleRotate(CMD c);


void doStageOne(vector<CMD> commands, char *file_path){

    stage_1_fp = fopen(file_path, "w");

    cur_matrix = Matrix::getIdentity(4);
    matrixStack.push_back(cur_matrix);

    //printf("Commands in stage:\n");
    for(int i=0; i<commands.size(); i++){
        CMD C = commands[i];

        if(strcmp(C.command, "triangle") == 0){
            //printf("Command triangle\n");
            handleTriangle(C);
        }
        else if(strcmp(C.command, "translate") == 0){
            //printf("Command translate\n");
            handleTranslate(C);
        }
        else if(strcmp(C.command, "scale") == 0){
            //printf("Command scale\n");
            handleScale(C);
        }
        else if(strcmp(C.command, "rotate") == 0){
            //printf("Command rotate\n");
            handleRotate(C);
        }
        else if(strcmp(C.command, "push") == 0){
            //printf("Command push\n");
            matrixStack.push_back(cur_matrix);
        }
        else if(strcmp(C.command, "pop") == 0){
            //printf("Command pop\n");
            cur_matrix = matrixStack.back();
            matrixStack.pop_back();
        }
        else if(strcmp(C.command, "end") == 0){
            //printf("Command end\n");
            break;
        }
    }
    fclose(stage_1_fp);
}



void handleTriangle(CMD c){
    Matrix temp;

    temp = Matrix::copyPoint(c.triangle.getA());
    temp = cur_matrix * temp;
    temp.normalize(3, 0);
    fprintf(stage_1_fp, "%.7lf %.7lf %.7lf\n", temp.getVal(0,0), temp.getVal(1,0), temp.getVal(2,0));

    temp = Matrix::copyPoint(c.triangle.getB());
    temp = cur_matrix * temp;
    temp.normalize(3, 0);
    fprintf(stage_1_fp, "%.7lf %.7lf %.7lf\n", temp.getVal(0,0), temp.getVal(1,0), temp.getVal(2,0));

    temp = Matrix::copyPoint(c.triangle.getC());
    temp = cur_matrix * temp;
    temp.normalize(3, 0);
    fprintf(stage_1_fp, "%.7lf %.7lf %.7lf\n", temp.getVal(0,0), temp.getVal(1,0), temp.getVal(2,0));

    fprintf(stage_1_fp, "\n");
}

void handleTranslate(CMD c){
    Matrix temp = Matrix::getIdentity(4);

    temp.setVal(0, 3, c.point.getX());
    temp.setVal(1, 3, c.point.getY());
    temp.setVal(2, 3, c.point.getZ());

    cur_matrix = cur_matrix * temp;
}

void handleScale(CMD c){
    Matrix temp = Matrix::getIdentity(4);

    temp.setVal(0, 0, c.point.getX());
    temp.setVal(1, 1, c.point.getY());
    temp.setVal(2, 2, c.point.getZ());

    cur_matrix = cur_matrix * temp;
}

void handleRotate(CMD c){
    Matrix temp = Matrix::getIdentity(4);

    double angle = c.angle;
    Point axis = Point::unitPoint(c.point);

    Point c1 = Point::rotate3d(angle, Point(1,0,0), axis);
    Point c2 = Point::rotate3d(angle, Point(0,1,0), axis);
    Point c3 = Point::rotate3d(angle, Point(0,0,1), axis);

    temp.copyPointToColumn(0, c1);
    temp.copyPointToColumn(1, c2);
    temp.copyPointToColumn(2, c1);

    cur_matrix = cur_matrix * temp;
}


#endif
