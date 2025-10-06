#ifndef _MATRIX_CPP_
#define _MATRIX_CPP_

#include "matrix.h"
#include <stdio.h>
#include <iostream>
#include <iomanip>
using namespace std;

//  Constructor

int Matrix::intLen = 4;
int Matrix::fracLen = 8;
int Matrix::len = Matrix::intLen + Matrix::fracLen + 4 + 1;
long long Matrix::fracMult = 100000000;

void Matrix::initiate(){
    len = Matrix::intLen + Matrix::fracLen + 4 + 1;
    fracMult = 1;
    for(int i=0; i<fracLen; i++) fracMult *= 10;
}

Matrix::Matrix(){
    r = 0;
    c = 0;
    arr = NULL;
}

Matrix::Matrix(int r, int c){
    this->r = r;
    this->c = c;
    arr = new double*[r];
    for(int i=0; i<r; i++) arr[i] = new double[c];

    for(int i=0; i<r; i++)
        for(int j=0; j<c; j++) this->arr[i][j] = 0;
}

Matrix::Matrix(int r, int c, double **arr){
    this->r = r;
    this->c = c;
    this->arr = new double*[r];
    for(int i=0; i<r; i++) this->arr[i] = new double[c];

    for(int i=0; i<r; i++)
        for(int j=0; j<c; j++) this->arr[i][j] = arr[i][j];
}

Matrix::Matrix(const Matrix &m){
    this->r = m.r;
    this->c = m.c;
    this->arr = new double*[r];
    for(int i=0; i<r; i++) this->arr[i] = new double[c];

    for(int i=0; i<r; i++)
        for(int j=0; j<c; j++) this->arr[i][j] = m.arr[i][j];
}

Matrix::~Matrix(){
    if(arr == NULL) return ;

    for(int i=0; i<r; i++) delete[] arr[i];
    delete[] arr;
}





//  GETTERS AND SETTERS

void Matrix::printDouble(const double &v){
    double s = 1.0;
    if(fabs(v) > EPS && v < 0) s = 0-s;

    char sign = 0;
    long long integer = (long long) v;
    double f = (v - integer) * fracMult + s*0.5;
    long long fraction = (long long) f;

    if(integer < 0) {
        sign = '-';
        integer = 0-integer;
    }
    else if(integer == 0 && fraction < 0){
        sign = '-';
        fraction = 0-fraction;
    }

    cout << setfill('0') << sign << setw(intLen) << integer << "."
         << setw(fracLen) << fraction;
}


int Matrix::getR(){ return r; }

int Matrix::getC(){ return c; }

double** Matrix::getArr(){ return arr; }

double Matrix::getVal(int r, int c){
    if(r >= this->r || c >= this->c) return 0;
    return arr[r][c];
}

void Matrix::print(){
    printf("\nPrinting Matrix\n");
    printf("r %d c %d\n", r, c);

    for(int i=0; i<=len*c; i++) printf("-");
    printf("\n");

    for(int i=0; i<r; i++){
        printf("| ");
        for(int j=0; j<c; j++) {
            printDouble(arr[i][j]);
            printf(" | ");
        }
        printf("\n");
    }

    for(int i=0; i<=len*c; i++) printf("-");
    printf("\n");
}

void Matrix::setRC(int r, int c){
    this->r = r;
    this->c = c;
    arr = new double*[r];
    for(int i=0; i<r; i++) arr[i] = new double[c];

    for(int i=0; i<r; i++)
        for(int j=0; j<c; j++) this->arr[i][j] = 0;
}

void Matrix::setVal(int r, int c, double v){
    if(r >= this->r || c >= this->c) return ;
    arr[r][c] = v;
}

void Matrix::setMatrix(const Matrix &m){
    this->r = m.r;
    this->c = m.c;
    this->arr = new double*[r];
    for(int i=0; i<r; i++) this->arr[i] = new double[c];

    for(int i=0; i<r; i++)
        for(int j=0; j<c; j++) this->arr[i][j] = m.arr[i][j];
}






//  OPERATORS


Matrix Matrix::operator= (const Matrix &m){
    this->r = m.r;
    this->c = m.c;
    this->arr = new double*[r];
    for(int i=0; i<r; i++) this->arr[i] = new double[c];

    for(int i=0; i<r; i++)
        for(int j=0; j<c; j++) this->arr[i][j] = m.arr[i][j];

    return *this;
}

Matrix Matrix::operator+ (const Matrix &m){
    Matrix ret(r, c);
    if(r != m.r || c != m.c) return ret;

    for(int i=0; i<r; i++)
        for(int j=0; j<c; j++) ret.arr[i][j] = arr[i][j] + m.arr[i][j];

    return ret;
}

Matrix Matrix::operator+ (double k){
    Matrix ret(r, c);

    for(int i=0; i<r; i++)
        for(int j=0; j<c; j++) ret.arr[i][j] = arr[i][j] + k;

    return ret;
}

Matrix Matrix::operator- (const Matrix &m){
    Matrix ret(r, c);
    if(r != m.r || c != m.c) return ret;

    for(int i=0; i<r; i++)
        for(int j=0; j<c; j++) ret.arr[i][j] = arr[i][j] - m.arr[i][j];

    return ret;
}

Matrix Matrix::operator- (double k){
    Matrix ret(r, c);

    for(int i=0; i<r; i++)
        for(int j=0; j<c; j++) ret.arr[i][j] = arr[i][j] - k;

    return ret;
}

Matrix Matrix::operator* (const Matrix &m){
    if(c != m.r) return Matrix(1,1);

    Matrix ret(r, m.c);
    for(int i=0; i<r; i++){
        for(int j=0; j<m.c; j++){
            double v = 0;
            for(int k=0; k<c; k++) v += arr[i][k] * m.arr[k][j];

            ret.arr[i][j] = v;
        }
    }
    return ret;
}

Matrix Matrix::operator* (double k){
    Matrix ret(r, c);

    for(int i=0; i<r; i++)
        for(int j=0; j<c; j++) ret.arr[i][j] = arr[i][j] * k;

    return ret;
}

Matrix Matrix::operator/ (double k){
    Matrix ret(r, c);
    if(fabs(k) < EPS) return ret;

    for(int i=0; i<r; i++)
        for(int j=0; j<c; j++) ret.arr[i][j] = arr[i][j] / k;

    return ret;
}





//  OTHERS

void Matrix::normalize(int r_t, int c_t){
    double v = 1.0;
    if(r_t < r && c_t < c) v = arr[r_t][c_t];

    if(fabs(v) < EPS) v = 1.0;
    *this = *this/v;
}

double Matrix::getCofactor(int r_t, int c_t){
    double ret = 0;
    if(r_t >= r || c_t >= c) return ret;
    else if(r != c) return 0;
    else if(r == 1) return 1;

    if((r_t + c_t) % 2 == 0) ret = 1;
    else ret = -1;

    Matrix temp(r-1, c-1);
    for(int i=0; i<r; i++){
        if(i == r_t) continue;

        int ii = i;
        if(i > r_t) ii--;

        for(int j=0; j<c; j++){
            if(j == c_t) continue;

            int jj = j;
            if(j > c_t) jj--;

            temp.arr[ii][jj] = arr[i][j];
        }
    }

    ret = ret * temp.getDeterminant();
    return ret;
}

double Matrix::getDeterminant(){
    double ret = 0;
    if(r != c) return ret;
    else if(r == 1) return arr[0][0];

    for(int i=0; i<r; i++)
        ret += arr[i][0] * getCofactor(i,0);
    return ret;
}

Matrix Matrix::getIdentity(int r){
    Matrix ret(r, r);

    for(int i=0; i<r; i++) ret.arr[i][i] = 1.0;
    return ret;
}




Matrix Matrix::copyPoint(Point a){
    Matrix ret(4, 1);
    ret.arr[0][0] = a.getX();
    ret.arr[1][0] = a.getY();
    ret.arr[2][0] = a.getZ();
    ret.arr[3][0] = 1;

    return ret;
}

void Matrix::copyPointToRow(int row, Point p){
    if(row >= r) return;

    arr[row][0] = p.getX();
    if(r > 1) arr[row][1] = p.getY();
    if(r > 2) arr[row][2] = p.getZ();
}

void Matrix::copyPointToColumn(int col, Point p){
    if(col >= c) return;

    arr[0][col] = p.getX();
    if(c > 1) arr[1][col] = p.getY();
    if(c > 2) arr[2][col] = p.getZ();
}

#endif
