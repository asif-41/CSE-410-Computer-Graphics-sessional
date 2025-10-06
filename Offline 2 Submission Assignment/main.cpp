#include <stdio.h>
#include <iostream>
#include <vector>
#include <string.h>

#include "headers/point.h"
#include "headers/point.cpp"
#include "headers/matrix.h"
#include "headers/matrix.cpp"

#include "headers/triangle.h"
#include "headers/triangle.cpp"

#include "headers/cmd.h"

#include "stage_1.cpp"
#include "stage_2.cpp"
#include "stage_3.cpp"
#include "stage_4.cpp"

using namespace std;



double fovY, aspectRatio, near, far;
Point eye, look;
Point look_vec, up_vec, right_vec;
vector<CMD> commands;

double screenWidth, screenHeight;
double xLeft, xRight;
double yBottom, yTop;
double zFront, zRear;



char *scene_path = "scene.txt";
char *config_path = "config.txt";
void input();

char *stage_1_path = "stage1.txt";
char *stage_2_path = "stage2.txt";
char *stage_3_path = "stage3.txt";
char *z_buffer_path = "z_buffer.txt";


void printInitial();

int main(){

    input();
    //printInitial();


    doStageOne(commands, stage_1_path);
    doStageTwo(stage_1_path, stage_2_path, look_vec, up_vec, right_vec, eye);
    doStageThree(stage_2_path, stage_3_path, fovY, aspectRatio, near, far);
    doStageFour(stage_3_path, z_buffer_path, screenWidth, screenHeight, xLeft, xRight, yBottom, yTop, zFront, zRear);
return 0;
}



void input(){
    FILE *scene_file = fopen(scene_path, "r");
    FILE *config_file = fopen(config_path, "r");

    char cmd[100];
    double x,y,z,a;

    fscanf(scene_file, "%lf %lf %lf", &x, &y, &z);
    eye = Point(x, y, z);

    fscanf(scene_file, "%lf %lf %lf", &x, &y, &z);
    look = Point(x, y, z);

    fscanf(scene_file, "%lf %lf %lf", &x, &y, &z);
    up_vec = Point(x, y, z);

    look_vec = Point::unitPoint(look-eye);
    up_vec = Point::unitPoint(up_vec);
    right_vec = Point::crossUnit(look_vec, up_vec);

    fscanf(scene_file, "%lf %lf %lf %lf", &fovY, &aspectRatio, &near, &far);

    while(fscanf(scene_file, "%s", cmd) != EOF){
        if(strcmp(cmd, "triangle") == 0){
            Point A, B, C;
            fscanf(scene_file, "%lf %lf %lf", &x, &y, &z);
            A = Point(x, y, z);
            fscanf(scene_file, "%lf %lf %lf", &x, &y, &z);
            B = Point(x, y, z);
            fscanf(scene_file, "%lf %lf %lf", &x, &y, &z);
            C = Point(x, y, z);

            CMD cc;
            strcpy(cc.command, cmd);
            cc.triangle = Triangle(A, B, C);
            commands.push_back(cc);
        }
        else if(strcmp(cmd, "translate") == 0 || strcmp(cmd, "scale") == 0){
            fscanf(scene_file, "%lf %lf %lf", &x, &y, &z);

            CMD cc;
            strcpy(cc.command, cmd);
            cc.point = Point(x, y, z);
            commands.push_back(cc);
        }
        else if(strcmp(cmd, "rotate") == 0){
            fscanf(scene_file, "%lf %lf %lf %lf", &a, &x, &y, &z);

            CMD cc;
            strcpy(cc.command, cmd);
            cc.point = Point(x, y, z);
            cc.angle = a;
            commands.push_back(cc);
        }
        else if(strcmp(cmd, "push") == 0 || strcmp(cmd, "pop") == 0 || strcmp(cmd, "end") == 0){
            CMD cc;
            strcpy(cc.command, cmd);
            commands.push_back(cc);
        }
    }

    fscanf(config_file, "%lf %lf", &screenWidth, &screenHeight);
    fscanf(config_file, "%lf", &xLeft);
    fscanf(config_file, "%lf", &yBottom);
    fscanf(config_file, "%lf %lf", &zFront, &zRear);

    xRight = 0-xLeft;
    yTop = 0-yBottom;

    fclose(scene_file);
    fclose(config_file);
}

void printInitial(){
    printf("Eye: ");
    eye.print();

    printf("Look: ");
    look.print();

    printf("Look vector: ");
    look_vec.print();

    printf("Up vector: ");
    up_vec.print();

    printf("Right vector: ");
    right_vec.print();

    printf("fovy %lf aspect ratio %lf near %lf far %lf\n\n", fovY, aspectRatio, near, far);

    printf("Screen: width %lf, height %lf\n", screenWidth, screenHeight);
    printf("xLimit: low %lf, high %lf\n", xLeft, xRight);
    printf("yLimit: low %lf, high %lf\n", yBottom, yTop);
    printf("zLimit: low %lf, high %lf\n", zFront, zRear);

    printf("Commands:\n");
    for(int i=0; i<commands.size(); i++){
        CMD C = commands[i];

        if(strcmp(C.command, "triangle") == 0){
            printf("%s\n", C.command);
            C.triangle.print();
            printf("\n");
        }
        else if(strcmp(C.command, "translate") == 0 || strcmp(C.command, "scale") == 0){
            printf("%s\n", C.command);
            C.point.print();
            printf("\n");
        }
        else if(strcmp(C.command, "rotate") == 0){
            printf("%s\n", C.command);
            printf("angle %lf, axis", C.angle);
            C.point.print();
        }
        else if(strcmp(C.command, "push") == 0 || strcmp(C.command, "pop") == 0 || strcmp(C.command, "end") == 0){
            printf("%s\n", C.command);
        }
    }
}



