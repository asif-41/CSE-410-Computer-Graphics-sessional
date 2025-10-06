#ifndef _HEADER_CPP_
#define _HEADER_CPP_

#include <math.h>
#include <stdlib.h>
#include <ostream>
#include <stdio.h>
#include <math.h>
#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <utility>

#include <windows.h>
#include <GL/glut.h>


#include "1705041_classes.h"
using namespace std;

#define pi (2*acos(-0.0))
#define EPS 1e-8

#define amb_loc 0
#define dif_loc 1
#define spec_loc 2
#define refl_loc 3
#define refr_loc 4


double epsilon;
int rec_level;

vector<Light *> lights;
vector<Object *> objects;

double roundTill(double x, double till){
    double m = 1.0;
    for(int i=0; i<till; i++) m *= 10.0;

    double ret = double(int(x * m + 0.5))/m;
    return ret;
}



//  POINT 

point::point() {}
point::point(double a, double b, double c){
    x = a;
    y = b; 
    z = c;
}
point point::operator- () {
    return point(-x,-y,-z);
}
point point::operator+ (double k) {
    return point(x+k, y+k, z+k);
}
point point::operator+ (point p) {
    return point(x+p.x, y+p.y, z+p.z);
}
point point::operator+= (point p) {
    return point(x+p.x, y+p.y, z+p.z);
}
point point::operator- (point p) {
    return point(x-p.x, y-p.y, z-p.z);
}
point point::operator* (double k) {
    return point(x*k, y*k, z*k);
}
point point::operator* (point p) {
    return point(x*p.x, y*p.y, z*p.z);
}
point point::operator/ (double k) {
    return point(x/k, y/k, z/k);
}
bool point::operator== (point p) {
    return fabs(p.x-x)<EPS && fabs(p.y-y)<EPS && fabs(p.z-z)<EPS;
}
point point::operator= (const point &pp){
    this->x = pp.x;
    this->y = pp.y;
    this->z = pp.z;

    return *this;
}

void point::print(ostream &os) {
    os << "(" << x << "," << y << "," << z << ")";
}

void point::setMin(point p) {
    x = min(x, p.x);
    y = min(y, p.y);
    z = min(z, p.z);
}

double point::modulousPoint(point a){
    return sqrt(a.x*a.x + a.y*a.y + a.z*a.z);
}
point point::unitPoint(point a){
    double l = sqrt(a.x*a.x + a.y*a.y + a.z*a.z);
    if(fabs(l) < EPS) l = 1.0;
    return point(a.x/l, a.y/l, a.z/l);
}
double point::dot(point a, point b){
    return a.x*b.x + a.y*b.y + a.z*b.z;
}
point point::cross(point a, point b){
    return 
        point(
            a.y*b.z-a.z*b.y,
            -(a.x*b.z-a.z*b.x),
            a.x*b.y-a.y*b.x
    );
}
point point::crossUnit(point a, point b){
    return unitPoint(
        point( 
            cross(a, b)
    ));
}
double point::angleBetween(point a, point b){
    double d = dot(a, b);
    double l = modulousPoint(a) * modulousPoint(b);
    if(fabs(l) < EPS) l = 1.0;

    double dd = d/l;

    dd = roundTill(dd, 5);
    return acos(dd)*180.0/pi;
}
point point::toPoint(point strt, point dir, double len){
    point unitDir = unitPoint(dir);
    return point(
        strt.x+len*unitDir.x, strt.y+len*unitDir.y, strt.z+len*unitDir.z
    );
}
point point::rotateVec(double angle, point a, point a_t){
    a = unitPoint(a);
    a_t = unitPoint(a_t);
    angle = angle*pi/180.0;
    return unitPoint(point(
        a.x*cos(angle)+a_t.x*sin(angle),
        a.y*cos(angle)+a_t.y*sin(angle),
        a.z*cos(angle)+a_t.z*sin(angle)
    ));
}
point point::rotateVec3d(double angle, point vec, point wrt){
    point temp = crossUnit(wrt, vec);
    point temp1 = crossUnit(temp, wrt);
    point rotProj = rotateVec(angle, temp1, temp);
    double angBet = 90 - angleBetween(vec, wrt);
    point ret = rotateVec(angBet, unitPoint(rotProj), unitPoint(wrt));  
    
    return ret;
}



//  RAY

ray::ray() {}
ray::ray(point strt, point dir, point col){
    this->strt = strt;
    this->dir = point::unitPoint(dir);
    this->col = col;
}

void ray::print(ostream &os) {
    os << "start: ";
    strt.print(os);
    os << " direction: ";
    dir.print(os);
    os << " color: ";
    col.print(os);
    os << "\n";
}



//  MATRIX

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




Matrix Matrix::copyPoint(point a){
    Matrix ret(4, 1);
    ret.arr[0][0] = a.x;
    ret.arr[1][0] = a.y;
    ret.arr[2][0] = a.z;
    ret.arr[3][0] = 1;

    return ret;
}

void Matrix::copyPointToRow(int row, point p){
    if(row >= r) return;

    arr[row][0] = p.x;
    if(r > 1) arr[row][1] = p.y;
    if(r > 2) arr[row][2] = p.z;
}

void Matrix::copyPointToColumn(int col, point p){
    if(col >= c) return;

    arr[0][col] = p.x;
    if(c > 1) arr[1][col] = p.y;
    if(c > 2) arr[2][col] = p.z;
}








//  OBJECT

int floorShine;
double floorCo[4];

Object::Object() {
    ref_point = point(0, 0, 0);
    col = point(0, 0, 0);
    height = 0;
    width = 0;
    length = 0;
    shine = 0;

    for(int i = 0; i < 4; i++) coEfficients[i] = 0;
    for(int i = 0; i < 7; i++) ref_coEfficients[i] = 0;
    for(int i = 0; i < 10; i++) eqn_coEfficients[i] = 0;

}
Object::Object(point ref_point, double height, double width, double length, point col, int shine, double *coEfficients, double *refCoEfficients, double *eqnCoEfficients) {
    this->ref_point = ref_point;
    this->height = height;
    this->width = width;
    this->length = length;
    this->col = col;
    this->shine = shine;

    if(coEfficients != NULL) {
        for(int i = 0; i < 4; i++)  this->coEfficients[i] = coEfficients[i];
    }
    if(refCoEfficients != NULL) {
        for(int i = 0; i < 7; i++)  this->ref_coEfficients[i] = refCoEfficients[i];
    }
    if(eqnCoEfficients != NULL) {
        for(int i = 0; i < 10; i++)  this->eqn_coEfficients[i] = eqnCoEfficients[i];
    }
}

void Object::setRefPoint(point p) { this->ref_point = p; }
void Object::setColor(point c) { this->col = c; }
void Object::setHeight(double h) { this->height = h; }
void Object::setWidth(double w) { this->width = w; }
void Object::setLength(double l) { this->length = l; }
void Object::setShine(int s) { this->shine = s; }
void Object::setCoEfficients(double *coEfficients) {
    if(coEfficients != NULL) {
        for(int i = 0; i < 5; i++)  this->coEfficients[i] = coEfficients[i];
    }
}
void Object::setRefCoEfficients(double *refCoEfficients) {
    if(refCoEfficients != NULL) {
        for(int i = 0; i < 7; i++)  this->ref_coEfficients[i] = refCoEfficients[i];
    }
}
void Object::setEqnCoEfficients(double *eqnCoEfficients) {
    if(eqnCoEfficients != NULL) {
        for(int i = 0; i < 10; i++)  this->eqn_coEfficients[i] = eqnCoEfficients[i];
    }
}
void Object::setCoEfficients(double val, int loc) { this->coEfficients[loc] = val; }
void Object::setRefCoEfficients(double val, int loc) { this->ref_coEfficients[loc] = val; }
void Object::setEqnCoEfficients(double val, int loc) { this->eqn_coEfficients[loc] = val; }

point Object::getRefPoint() { return this->ref_point; }
point Object::getColor() { return this->col; }
point Object::getColorAt(point p) { return this->col; }
double Object::getHeight() { return this->height; }
double Object::getWidth() { return this->width; }
double Object::getLength() { return this->length; }
int Object::getShine() { return this->shine; }
double *Object::getCoEfficients() { return this->coEfficients; }
double *Object::getRefCoEfficients() { return this->ref_coEfficients; }
double *Object::getEqnCoEfficients() { return this->eqn_coEfficients; }
double Object::getCoEfficients(int loc) { return this->coEfficients[loc]; }
double Object::getRefCoEfficients(int loc) { return this->ref_coEfficients[loc]; }
double Object::getEqnCoEfficients(int loc) { return this->eqn_coEfficients[loc]; }


Sphere::Sphere() : Object() {}
Sphere::Sphere(point c, double r, point col, double *coEfficients, int shine) 
    : Object(c, r, r, r, col, shine, coEfficients, NULL, NULL) {}

void Sphere::setCenter(point c) { this->ref_point = c; }
void Sphere::setRadius(double r) { this->height = r; this->width = r; this->length = r; }

point Sphere::getCenter() { return this->ref_point; }
double Sphere::getRadius() { return this->height; }

void Sphere::print(ostream &os) {
    os << "Sphere: \ncenter: ";
    this->ref_point.print(os);
    os <<"\n";

    os << "radius: " << this->height << "\n";

    os << "color: ";
    this->col.print(os);
    os << "\n";
    os << "shine: " << this->shine << "\n";

    os << "coefficients: ";
    for(int i = 0; i < 4; i++)  os << this->coEfficients[i] << " ";
    os << "\n";

    // os << "ref coefficients: " ;
    // for(int i = 0; i < 7; i++)  os << this->ref_coEfficients[i] << " ";
    // os << "\n";

    // os << "eqn coefficients: ";
    // for(int i = 0; i < 10; i++)  os << this->eqn_coEfficients[i] << " ";
    // os << "\n\n";
}




General::General() : Object() {}
General::General(double *eqnCoEfficients, point refPoint, double length, double width, double height, point col, double *coEfficients, int shine) 
    : Object(refPoint, height, width, length, col, shine, coEfficients, NULL, eqnCoEfficients) {}

void General::print(ostream &os) {
    os << "Gneral: \nref_point: ";
    this->ref_point.print(os);
    os <<"\n";

    os << "height: " << this->height << " width: " << this->width << " length: " << this->length << "\n";

    os << "color: ";
    this->col.print(os);
    os << "\n";
    os << "shine: " << this->shine << "\n";

    os << "coefficients: ";
    for(int i = 0; i < 4; i++)  os << this->coEfficients[i] << " ";
    os << "\n";

    // // os << "ref coefficients: " ;
    // // for(int i = 0; i < 7; i++)  os << this->ref_coEfficients[i] << " ";
    // // os << "\n";

    os << "eqn coefficients: ";
    for(int i = 0; i < 10; i++)  os << this->eqn_coEfficients[i] << " ";
    os << "\n\n";
}





Triangle::Triangle() : Object() {}
Triangle::Triangle(point v[3], point col, double *coEfficients, int shine) 
    : Object(point(0,0,0), 0, 0, 0, col, shine, coEfficients, NULL, NULL) {
    for(int i = 0; i < 3; i++)  this->v[i] = v[i];
}

void Triangle::setVertex(point v[3]) {
    for(int i = 0; i < 3; i++)  this->v[i] = v[i];
}
void Triangle::setVertex(point v, int loc) { this->v[loc] = v; }

point Triangle::getVertex(int loc) { return this->v[loc]; }
point *Triangle::getVertex() { return this->v; }

void Triangle::print(ostream &os) {
    os << "Triangle: \n";

    os << "color: ";
    this->col.print(os);
    os << "\n";
    os << "shine: " << this->shine << "\n";

    os << "Vertices: \n";
    for(int i = 0; i < 3; i++) {
        this->v[i].print(os);
        os << " ";
    }
    os << "\n";

    os << "coefficients: ";
    for(int i = 0; i < 4; i++)  os << this->coEfficients[i] << " ";
    os << "\n";

    // os << "ref coefficients: " ;
    // for(int i = 0; i < 7; i++)  os << this->ref_coEfficients[i] << " ";
    // os << "\n";

    // os << "eqn coefficients: ";
    // for(int i = 0; i < 10; i++)  os << this->eqn_coEfficients[i] << " ";
    // os << "\n\n";
}






RectangleC::RectangleC() : Object() {}
RectangleC::RectangleC(point v[4], point col, double *coEfficients, int shine) 
    : Object(point(0,0,0), 0, 0, 0, col, shine, coEfficients, NULL, NULL) {
    for(int i = 0; i < 4; i++)  this->v[i] = v[i];
}

void RectangleC::setVertex(point v[4]) {
    for(int i = 0; i < 4; i++)  this->v[i] = v[i];
}
void RectangleC::setVertex(point v, int loc) { this->v[loc] = v; }

point RectangleC::getVertex(int loc) { return this->v[loc]; }
point *RectangleC::getVertex() { return this->v; }

void RectangleC::print(ostream &os) {
    os << "Rectangle: \n";

    os << "color: ";
    this->col.print(os);
    os << "\n";
    os << "shine: " << this->shine << "\n";

    os << "Vertices: \n";
    for(int i = 0; i < 4; i++) {
        this->v[i].print(os);
        os << " ";
    }
    os << "\n";

    os << "coefficients: ";
    for(int i = 0; i < 4; i++)  os << this->coEfficients[i] << " ";
    os << "\n";

    // os << "ref coefficients: " ;
    // for(int i = 0; i < 7; i++)  os << this->ref_coEfficients[i] << " ";
    // os << "\n";

    // os << "eqn coefficients: ";
    // for(int i = 0; i < 10; i++)  os << this->eqn_coEfficients[i] << " ";
    // os << "\n\n";
}




Prism::Prism() : Object() {}
Prism::Prism(point v1[3], double  dist, point col, double *coEfficients, double *ref_coEfficients, int shine)
    : Object(point(0,0,0), 0, 0, 0, col, shine, coEfficients, ref_coEfficients, NULL){

    this->coEfficients[4] = coEfficients[4];
    length = dist;
    a = Triangle(v1, col, coEfficients, shine);

    point dir = - point::crossUnit(v1[1] - v1[0], v1[2] - v1[0]);
    
    point v2[3];
    v2[0] = v1[0] + dir * dist;
    v2[1] = v1[1] + dir * dist;
    v2[2] = v1[2] + dir * dist;
    b = Triangle(v2, col, coEfficients, shine);

    point temp[4];
    
    temp[0] = v1[0];
    temp[1] = v1[1];
    temp[2] = v2[1];
    temp[3] = v2[0];
    A = RectangleC(temp, col, coEfficients, shine);
    
    temp[0] = v1[1];
    temp[1] = v1[2];
    temp[2] = v2[2];
    temp[3] = v2[1];
    B = RectangleC(temp, col, coEfficients, shine);
    
    temp[0] = v1[2];
    temp[1] = v1[0];
    temp[2] = v2[0];
    temp[3] = v2[2];
    C = RectangleC(temp, col, coEfficients, shine);
}

void Prism::setTriangleA(Triangle a) { this->a = a; }
void Prism::setTriangleB(Triangle b) { this->b = b; }
void Prism::setRectangleA(RectangleC A) { this->A = A; }
void Prism::setRectangleB(RectangleC B) { this->B = B; }
void Prism::setRectangleC(RectangleC C) { this->C = C; }

Triangle Prism::getTriangleA() { return a; }
Triangle Prism::getTriangleB() { return b; }
RectangleC Prism::getRectangleA() { return A; }
RectangleC Prism::getRectangleB() { return B; }
RectangleC Prism::getRectangleC() { return C; }

void Prism::print(ostream &os) {
    os << "Prism: \n";

    os << "color: ";
    this->col.print(os);
    os << "\n";
    os << "shine: " << this->shine << "\n";

    os << "Vertices 1: \n";
    for(int i = 0; i < 3; i++) {
        a.getVertex(i).print(os);
        os << " ";
    }
    os << "\n";

    os << "Vertices 2: \n";
    for(int i = 0; i < 3; i++) {
        b.getVertex(i).print(os);
        os << " ";
    }
    os << "\n";

    os << "coefficients: ";
    for(int i = 0; i < 5; i++)  os << this->coEfficients[i] << " ";
    os << "\n";

    os << "ref coefficients: " ;
    for(int i = 0; i < 7; i++)  os << this->ref_coEfficients[i] << " ";
    os << "\n";

    // os << "eqn coefficients: ";
    // for(int i = 0; i < 10; i++)  os << this->eqn_coEfficients[i] << " ";
    // os << "\n\n";
}






Floor::Floor() : Object() {}
Floor::Floor(double floorWidth, double tileWidth):
    Object(point( -floorWidth/2.0, -floorWidth/2.0, 0), 0, 0, tileWidth, point(0,0,0), floorShine, floorCo, NULL, NULL) {
        
        length = floorWidth;
        width = tileWidth;
    }

point Floor::getColorAt(point loc) {
    
    double tile_width = width;
    int tile_x, tile_y;
    tile_x = (int) ((loc.x-ref_point.x) / tile_width);
    tile_y = (int) ((loc.y-ref_point.y) / tile_width);

    double st = tile_x % 2;
    if(tile_y % 2 == 1) st = 1-st;

    if(st == 0) return point(0,0,0);
    else return point(1.0,1.0,1.0);
}

void Floor::print(ostream &os) {
    os << "Floor: \n";
    
    os << "Corner: ";
    this->ref_point.print(os);
    os <<"\n";

    os << "Length: " << this->length;
    os << " Tile Width: " << this->width;
    os << " shine: " << this->shine << "\n";

    os << "coefficients: ";
    for(int i = 0; i < 4; i++)  os << this->coEfficients[i] << " ";
    os << "\n";

    // os << "ref coefficients: " ;
    // for(int i = 0; i < 7; i++)  os << this->ref_coEfficients[i] << " ";
    // os << "\n";

    // os << "eqn coefficients: ";
    // for(int i = 0; i < 10; i++)  os << this->eqn_coEfficients[i] << " ";
    // os << "\n\n";
}





//  LIGHTS

Light::Light() {
    light_pos = point(0, 0, 0);
    color = point(0, 0, 0);
}
Light::Light(point light_pos, point color) {
    this->light_pos = light_pos;
    this->color = color;
}

void Light::setLightPos(point p) { this->light_pos = p; }
void Light::setColor(point c) { this->color = c; }

point Light::getLightPos() { return this->light_pos; }
point Light::getColor() { return this->color; }




PointLight::PointLight(point light_pos, point color) : Light(light_pos, color) {}

void PointLight::print(ostream &os) {
    os << "PointLight: \n";
    
    os << "light_pos: ";
    light_pos.print(os);
    os << "\n";

    os << "color: ";
    color.print(os);
    os << "\n";
}




SpotLight::SpotLight(point light_pos, point color, point dir, double cutoff) : Light(light_pos, color) {
    this->dir = point::unitPoint(dir);
    this->cutoff = cutoff;
}

void SpotLight::print(ostream &os) {
    os << "SpotLight: \n";
    
    os << "light_pos: ";
    light_pos.print(os);
    os << "\n";

    os << "color: ";
    color.print(os);
    os << "\n";

    os << "direction: ";
    dir.print(os);
    os << "\n";
    
    os << "cutoff: " << cutoff << "\n";
}

void SpotLight::setDir(point dir) { this->dir = point::unitPoint(dir); }
void SpotLight::setCutoff(double cutoff) { this->cutoff = cutoff; }

point SpotLight::getDir() { return this->dir; }
double SpotLight::getCutoff() { return this->cutoff; }




//  OPENGL

void drawAxesFunc(bool drawAxes){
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

void drawGridFunc(bool drawGrid){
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

void draw3dGridFunc(bool draw3dGrid){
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



void drawPoint(point p, point col){
    glPushMatrix();
    glColor3d(col.x,col.y,col.z);
    glBegin(GL_POINTS);
    glVertex3d(p.x,p.y,p.z);
    glEnd();
    glPopMatrix();
}

void drawRay(point dir, point strt, point col, double len){

    glPushMatrix();
    glColor3d(col.x,col.y,col.z);
    point unitA = point::unitPoint(dir);
    double l = len;

    glBegin(GL_LINES);
        glVertex3d(strt.x,strt.y,strt.z);   
        glVertex3d(strt.x+unitA.x*l,strt.y+unitA.y*l,strt.z+unitA.z*l);
    glEnd();
    glPopMatrix();
}

void drawLine(point dir, point mid, point col, double len){
    glPushMatrix();
    glColor3d(col.x,col.y,col.z);
    point unitA = point::unitPoint(dir);
    double l = len/2;
    glBegin(GL_LINES);
        glVertex3d(l*unitA.x+mid.x, l*unitA.y+mid.y, l*unitA.z+mid.z);
        glVertex3d(-l*unitA.x+mid.x, -l*unitA.y+mid.y, -l*unitA.z+mid.z);
    glEnd();
    glPopMatrix();
}

void drawSquare(double hlfLen, point midPoint, point axisW, point axisL, point col){
    double a = hlfLen*2;
    axisW = point::unitPoint(axisW);
    axisL = point::unitPoint(axisL);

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

void drawRectangle(double hlfWLen, double hlfLen, point midPoint, point axisW, point axisL, point col){
    double a = hlfWLen*2;
    double b = hlfLen*2;
    axisW = point::unitPoint(axisW);
    axisL = point::unitPoint(axisL);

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

void drawCircle(double rad, point c, point axisW, point axisL, point col, int slices){

    point temp = point::crossUnit(axisW, axisL);
    double ang = point::angleBetween(temp, point(0,0,1));
    temp = point::crossUnit(temp, point(0,0,1));

    point points[slices+1];
    
        for(int j=0; j<=slices; j++){
            double curA = j*(360.0/slices)*(pi/180.0);
            points[j] = point(rad*cos(curA), rad*sin(curA), 0);
        }
    
    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(c.x, c.y, c.z);
    glRotated(ang, temp.x, temp.y, temp.z);
    
    glBegin(GL_LINES);
        for(int j=0; j<slices; j++){
            glVertex3d(points[j].x,points[j].y,points[j].z);
            glVertex3d(points[j+1].x,points[j+1].y,points[j+1].z);
        }
    glEnd();
    glPopMatrix();
}

void drawPartCircle(double angXYL, double angXYH, double rad, point c, point axisW, point axisL, point col, int slices){

    point points[slices+1];
    point temp = point::crossUnit(axisW, axisL);
    double ang = point::angleBetween(temp, point(0,0,1));
    temp = point::crossUnit(temp, point(0,0,1));

        for(int j=0; j<=slices; j++){
            double curA = (angXYL+j*((angXYH-angXYL)/slices))*(pi/180.0);
            points[j] = point(rad*cos(curA), rad*sin(curA), 0);
        }
    
    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(c.x, c.y, c.z);
    glRotated(ang, temp.x, temp.y, temp.z);
    
    glBegin(GL_LINES);
        for(int j=0; j<slices; j++){
            glVertex3d(points[j].x,points[j].y,points[j].z);
            glVertex3d(points[j+1].x,points[j+1].y,points[j+1].z);
        }
    glEnd();
    glPopMatrix();
}

void drawCube(double hfLen, point midPoint, point midAxis, point leftAxis, point col[]){
    
    double a = hfLen*2;
    midAxis = point::unitPoint(midAxis);
    leftAxis = point::unitPoint(leftAxis);
    point frontAxis = point::crossUnit(midAxis, leftAxis);

    double len = sqrt(3*a*a);
    point A = point::unitPoint( midAxis+frontAxis+leftAxis);
    point B = point::unitPoint( midAxis+frontAxis-leftAxis);
    point C = point::unitPoint( -midAxis+frontAxis-leftAxis);
    point D = point::unitPoint( -midAxis+frontAxis+leftAxis);

    glPushMatrix();
    glTranslated(midPoint.x, midPoint.y, midPoint.z);

    glBegin(GL_QUADS);{
        // front
        glColor3d(col[0].x, col[0].y, col[0].z);
        glVertex3d(A.x*len/2, A.y*len/2, A.z*len/2);
        glVertex3d(B.x*len/2, B.y*len/2, B.z*len/2);
        glVertex3d(C.x*len/2, C.y*len/2, C.z*len/2);
        glVertex3d(D.x*len/2, D.y*len/2, D.z*len/2);
        
        // right
        glColor3d(col[1].x, col[1].y, col[1].z);
        glVertex3d(-A.x*len/2, -A.y*len/2, -A.z*len/2);
        glVertex3d(-D.x*len/2, -D.y*len/2, -D.z*len/2);
        glVertex3d(+B.x*len/2, +B.y*len/2, +B.z*len/2);
        glVertex3d(+C.x*len/2, +C.y*len/2, +C.z*len/2);
        
        // back
        glColor3d(col[2].x, col[2].y, col[2].z);
        glVertex3d(-A.x*len/2, -A.y*len/2, -A.z*len/2);
        glVertex3d(-B.x*len/2, -B.y*len/2, -B.z*len/2);
        glVertex3d(-C.x*len/2, -C.y*len/2, -C.z*len/2);
        glVertex3d(-D.x*len/2, -D.y*len/2, -D.z*len/2);
        
        // left
        glColor3d(col[3].x, col[3].y, col[3].z);
        glVertex3d(A.x*len/2, A.y*len/2, A.z*len/2);
        glVertex3d(D.x*len/2, D.y*len/2, D.z*len/2);
        glVertex3d(-B.x*len/2, -B.y*len/2, -B.z*len/2);
        glVertex3d(-C.x*len/2, -C.y*len/2, -C.z*len/2);
        
        // top
        glColor3d(col[4].x, col[4].y, col[4].z);
        glVertex3d(A.x*len/2, A.y*len/2, A.z*len/2);
        glVertex3d(B.x*len/2, B.y*len/2, B.z*len/2);
        glVertex3d(-D.x*len/2, -D.y*len/2, -D.z*len/2);
        glVertex3d(-C.x*len/2, -C.y*len/2, -C.z*len/2);
        
        // bottom
        glColor3d(col[5].x, col[5].y, col[5].z);
        glVertex3d(-A.x*len/2, -A.y*len/2, -A.z*len/2);
        glVertex3d(-B.x*len/2, -B.y*len/2, -B.z*len/2);
        glVertex3d(+D.x*len/2, +D.y*len/2, +D.z*len/2);
        glVertex3d(+C.x*len/2, +C.y*len/2, +C.z*len/2);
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
    point rotAxis = point::crossUnit(point(0,0,1), axis);
    double angg = point::angleBetween(point(0,0,1), axis);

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
    point rotAxis = point::crossUnit(point(0,0,1), axis);
    double angg = point::angleBetween(point(0,0,1), axis);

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

void drawCylinderFromMid(double h, double r, point center, point axis, point col, int slices, int stacks){
    point strt = point::toPoint(center, -axis, h/2.0);
    drawCylinder(h, r, strt, axis, col, slices, stacks);
}

void drawPartCylinderFromMid(double angXYL, double angXYH, double h, double r, point center, point axis, point col, int slices, int stacks){
    point strt = point::toPoint(center, -axis, h/2.0);
    drawPartCylinder(angXYL, angXYH, h, r, strt, axis, col, slices, stacks);
}

void drawEllipse(double a, double b, point c, point axisA, point axisB, point col, int slices){

    point temp = point::crossUnit(axisA, axisB);
    double ang = point::angleBetween(temp, point(0,0,1));
    temp = point::crossUnit(temp, point(0,0,1));

    point points[slices+1];
    
        for(int j=0; j<=slices; j++){
            double curA = j*(360.0/slices)*(pi/180.0);
            points[j] = point(a*sin(curA), b*cos(curA), 0);
        }
    
    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(c.x, c.y, c.z);
    glRotated(ang, temp.x, temp.y, temp.z);
    
    glBegin(GL_LINES);
        for(int j=0; j<slices; j++){
            glVertex3d(points[j].x,points[j].y,points[j].z);
            glVertex3d(points[j+1].x,points[j+1].y,points[j+1].z);
        }
    glEnd();
    glPopMatrix();
}

void drawPartEllipse(double angXYL, double angXYH, double a, double b, point c, point axisA, point axisB, point col, int slices){

    point points[slices+1];
    point temp = point::crossUnit(axisA, axisB);
    double ang = point::angleBetween(temp, point(0,0,1));
    temp = point::crossUnit(temp, point(0,0,1));

        for(int j=0; j<=slices; j++){
            double curA = (angXYL+j*((angXYH-angXYL)/slices))*(pi/180.0);
            points[j] = point(a*sin(curA), b*cos(curA), 0);
        }
    
    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(c.x, c.y, c.z);
    glRotated(ang, temp.x, temp.y, temp.z);
    
    glBegin(GL_LINES);
        for(int j=0; j<slices; j++){
            glVertex3d(points[j].x,points[j].y,points[j].z);
            glVertex3d(points[j+1].x,points[j+1].y,points[j+1].z);
        }
    glEnd();
    glPopMatrix();
}

void drawCone(double angle, double h, point strt, point axis, point col, int slices, int stacks){
    point points[stacks+1][slices+1];
    double hStep = h/stacks;
    double angStep = 360.0/slices;

    for(int i=0; i<=stacks; i++){
        double curH = i*hStep;
        double r = curH * tan(angle*pi/180.0);
        for(int j=0; j<=slices; j++){
            double curAng = j*angStep*pi/180.0;
            points[i][j] = point(
                r*cos(curAng), r*sin(curAng), curH
            );
        }
    }
    point rotAxis = point::crossUnit(point(0,0,1), axis);
    double angg = point::angleBetween(point(0,0,1), axis);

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

void drawTriangle(point a, point b, point c, point col){

    glPushMatrix();
    glColor3d(col.x, col.y, col.z);

    glBegin(GL_POLYGON);{
        glVertex3d(a.x, a.y, a.z);
        glVertex3d(b.x, b.y, b.z);
        glVertex3d(c.x, c.y, c.z);
        glVertex3d(a.x, a.y, a.z);
    }glEnd();
    glPopMatrix();
}

void drawRectangle(point a, point b, point c, point d, point col){

    glPushMatrix();
    glColor3d(col.x, col.y, col.z);

    glBegin(GL_POLYGON);{
        glVertex3d(a.x, a.y, a.z);
        glVertex3d(b.x, b.y, b.z);
        glVertex3d(c.x, c.y, c.z);
        glVertex3d(d.x, d.y, d.z);
        glVertex3d(a.x, a.y, a.z);
    }glEnd();
    glPopMatrix();
}





//  DRAW FUNCTIONS

void ray::draw(){
    drawRay(dir, strt, col, 100);
}

void PointLight::draw(){
    drawSphere(2, light_pos, color, 100, 100);
}

void SpotLight::draw(){
    drawCone(cutoff, 15, light_pos, dir, color, 100, 100);
}

void Sphere::draw(){
    drawSphere(height, ref_point, col, 100, 100);
}

void Triangle::draw(){
    drawTriangle(v[0], v[1], v[2], col);
}

void RectangleC::draw(){
    drawRectangle(v[0], v[1], v[2], v[3], col);
}

void Prism::draw(){
    drawTriangle(a.getVertex(0), a.getVertex(1), a.getVertex(2), col);
    drawTriangle(b.getVertex(0), b.getVertex(1), b.getVertex(2), col);
    
    drawRectangle(A.getVertex(0), A.getVertex(1), A.getVertex(2), A.getVertex(3), col);
    drawRectangle(B.getVertex(0), B.getVertex(1), B.getVertex(2), B.getVertex(3), col);
    drawRectangle(C.getVertex(0), C.getVertex(1), C.getVertex(2), C.getVertex(3), col);
}

void General::draw(){
    //  lagbe na
    // printf("General draw korbe ekhn!\n");
}

void Floor::draw(){
    double floor_width = length;
    double tile_width = width;
    int line_cnt = floor_width / tile_width;

    for(int i=0; i<line_cnt; i++){
        int st = i % 2;
        for(int j=0; j<line_cnt; j++){

            point add = point(i*tile_width, j*tile_width, 0);
            point strt = ref_point + add;
            point col;

            if(st == 0) col = point(0,0,0);
            else col = point(0.9,0.9,0.9);

            drawRectangle(strt, strt + point(tile_width, 0, 0), strt + point(tile_width, tile_width, 0), strt + point(0, tile_width, 0), col);
            st = 1-st;
        }
    }
}








//  OBJECT INTERSECTIONS



double Sphere::intersect(ray *r, point *color, int level){
    
    double t = -1.0;
    {
        point centerToStart = r->strt - ref_point;
        point uni_dir = r->dir;

        //  EQUATION -> At^2 + Bt + C = 0, A = 1
        double m = point::modulousPoint(centerToStart);
        double C = m*m - height*height;

        double B = 2*point::dot(centerToStart, uni_dir);

        if(B*B<4*C) return -1.0;
        else{
            double t1 = (-B + sqrt(B*B - 4*C))/2;
            double t2 = (-B - sqrt(B*B - 4*C))/2;

            if(t1>0 && t2>0) t = min(t1, t2);
            else if(t1>0) t = t1;
            else if(t2>0) t = t2;
            else return -1.0;
        }
    }


    if(level == 0) return t;

    point intersection = r->strt + r->dir*t;
    point intersectColor = getColorAt(intersection);
    point normal = point::unitPoint(intersection - ref_point);
    point *dummyColor = new point(0, 0, 0);

    //  check if the intersection is inside the sphere
    double dist = point::modulousPoint(ref_point-r->strt);
    if(dist < height) normal = -normal;


    //  ambient
    *dummyColor = *dummyColor + intersectColor*coEfficients[amb_loc];
    dummyColor->setMin(point(1.0,1.0,1.0));


    for(int i=0; i<lights.size(); i++){
        PointLight *pl = dynamic_cast<PointLight*>(lights[i]);
        SpotLight *spl = dynamic_cast<SpotLight*>(lights[i]);

        if(pl != nullptr){
            
            if(check_shadow(pl->getLightPos(), intersection, normal)) continue;
            light_contribution(pl->getLightPos(), pl->getColor(), r->dir, normal, intersection, intersectColor, 
                               coEfficients[dif_loc], coEfficients[spec_loc], shine, dummyColor);
        }
        else if(spl != nullptr){
            point pos_to_intersection = point::unitPoint(intersection - spl->getLightPos());
            double angle = point::angleBetween(pos_to_intersection, spl->getDir());
            if(angle > spl->getCutoff()) continue;

            if(check_shadow(spl->getLightPos(), intersection, normal)) continue;
            light_contribution(spl->getLightPos(), spl->getColor(), r->dir, normal, intersection, intersectColor, 
                               coEfficients[dif_loc], coEfficients[spec_loc], shine, dummyColor);
        }
    }

    *color = *color + *dummyColor;
    color->setMin(point(1.0,1.0,1.0));

    if(level >= rec_level) return t;


    dummyColor->setMin(point(0.0,0.0,0.0));
    refl_contribution(r->dir, intersection, normal, coEfficients[refl_loc], level, dummyColor);
    
    *color = *color + *dummyColor;
    color->setMin(point(1.0,1.0,1.0));
    return t;
}

double Triangle::intersect(ray *r, point *color, int level){
    double t = -1.0;
    {
        point t0 = v[0];
        point a = point::unitPoint(v[1] - v[0]);
        point b = point::unitPoint(v[2] - v[0]);
        point d = r->dir;

        point cnst = r->strt - t0;

        //  alpha*a + beta*b - t*dir = cnst
        Matrix A(3,3);
        A.copyPointToColumn(0, a);
        A.copyPointToColumn(1, b);
        A.copyPointToColumn(2, -d);

        Matrix B(3,3);
        B.copyPointToColumn(0, a);
        B.copyPointToColumn(1, b);
        B.copyPointToColumn(2, cnst);

        double A_det = A.getDeterminant();
        double B_det = B.getDeterminant();

        if(A_det == 0) return -1.0;
        else {
            t = B_det/A_det;
            if(t<0) return -1.0;

            point newPoint = r->strt + d*t;

            double A1, A2, A3, A4;
            A1 = point::modulousPoint( point::cross( v[1]-v[0], newPoint-v[0] ) ) * 0.5;
            A2 = point::modulousPoint( point::cross( v[2]-v[0], newPoint-v[0] ) ) * 0.5;
            A3 = point::modulousPoint( point::cross( v[2]-v[1], newPoint-v[1] ) ) * 0.5;
            A4 = point::modulousPoint( point::cross( v[1]-v[0], v[2]-v[0] ) ) * 0.5;
            if(fabs(A1+A2+A3 - A4) > EPS) return -1.0;
        }
    }



    if(level == 0) return t;

    point intersection = r->strt + r->dir*t;
    point intersectColor = getColorAt(intersection);
    point normal = point::crossUnit(v[1]-v[0], v[2]-v[0]);
    point *dummyColor = new point(0, 0, 0);

    //  check if the normal is on the same side as the ray
    double dotProd = point::dot(r->dir, normal);
    if(dotProd > 0) normal = -normal;


    //  ambient
    *dummyColor = *dummyColor + intersectColor*coEfficients[amb_loc];
    dummyColor->setMin(point(1.0,1.0,1.0));


    for(int i=0; i<lights.size(); i++){
        PointLight *pl = dynamic_cast<PointLight*>(lights[i]);
        SpotLight *spl = dynamic_cast<SpotLight*>(lights[i]);

        if(pl != nullptr){
            
            if(check_shadow(pl->getLightPos(), intersection, normal)) continue;
            light_contribution(pl->getLightPos(), pl->getColor(), r->dir, normal, intersection, intersectColor, 
                               coEfficients[dif_loc], coEfficients[spec_loc], shine, dummyColor);
        }
        else if(spl != nullptr){
            point pos_to_intersection = point::unitPoint(intersection - spl->getLightPos());
            double angle = point::angleBetween(pos_to_intersection, spl->getDir());
            if(angle > spl->getCutoff()) continue;

            if(check_shadow(spl->getLightPos(), intersection, normal)) continue;
            light_contribution(spl->getLightPos(), spl->getColor(), r->dir, normal, intersection, intersectColor, 
                               coEfficients[dif_loc], coEfficients[spec_loc], shine, dummyColor);
        }
    }

    *color = *color + *dummyColor;
    color->setMin(point(1.0,1.0,1.0));

    if(level >= rec_level) return t;


    dummyColor->setMin(point(0.0,0.0,0.0));
    refl_contribution(r->dir, intersection, normal, coEfficients[refl_loc], level, dummyColor);
    
    *color = *color + *dummyColor;
    color->setMin(point(1.0,1.0,1.0));
    return t;
}

double RectangleC::intersect(ray *r, point *color, int level){
    
    double t = -1.0;
    {
        point t0 = v[0];
        point a = point::unitPoint(v[1] - v[0]);
        point b = point::unitPoint(v[3] - v[0]);
        point d = r->dir;

        point cnst = r->strt - t0;

        //  alpha*a + beta*b - t*dir = cnst
        Matrix A(3,3);
        A.copyPointToColumn(0, a);
        A.copyPointToColumn(1, b);
        A.copyPointToColumn(2, -d);

        double A_det = A.getDeterminant();
        if(A_det == 0) return -1.0;

        Matrix B(3,3);

        B.copyPointToColumn(0, a);
        B.copyPointToColumn(1, b);
        B.copyPointToColumn(2, cnst);
        t = B.getDeterminant() / A_det;

        B.copyPointToColumn(0, cnst);
        B.copyPointToColumn(1, b);
        B.copyPointToColumn(2, -d);
        double alpha = B.getDeterminant() / A_det;

        B.copyPointToColumn(0, a);
        B.copyPointToColumn(1, cnst);
        B.copyPointToColumn(2, -d);
        double beta = B.getDeterminant() / A_det;
        
        double lenA = point::modulousPoint(v[1] - v[0]);
        double lenb = point::modulousPoint(v[3] - v[0]);

            if(t<0) return -1.0;
            else if(alpha < 0 || alpha > lenA) return -1.0;
            else if(beta < 0 || beta > lenb) return -1.0;
    }
    

    if(level == 0) return t;

    point intersection = r->strt + r->dir*t;
    point intersectColor = getColorAt(intersection);
    point normal = point::crossUnit(v[1]-v[0], v[3]-v[0]);
    point *dummyColor = new point(0, 0, 0);

    //  check if the normal is on the same side as the ray
    double dotProd = point::dot(r->dir, normal);
    if(dotProd > 0) normal = -normal;


    //  ambient
    *dummyColor = *dummyColor + intersectColor*coEfficients[amb_loc];
    dummyColor->setMin(point(1.0,1.0,1.0));


    for(int i=0; i<lights.size(); i++){
        PointLight *pl = dynamic_cast<PointLight*>(lights[i]);
        SpotLight *spl = dynamic_cast<SpotLight*>(lights[i]);

        if(pl != nullptr){
            
            if(check_shadow(pl->getLightPos(), intersection, normal)) continue;
            light_contribution(pl->getLightPos(), pl->getColor(), r->dir, normal, intersection, intersectColor, 
                               coEfficients[dif_loc], coEfficients[spec_loc], shine, dummyColor);
        }
        else if(spl != nullptr){
            point pos_to_intersection = point::unitPoint(intersection - spl->getLightPos());
            double angle = point::angleBetween(pos_to_intersection, spl->getDir());
            if(angle > spl->getCutoff()) continue;

            if(check_shadow(spl->getLightPos(), intersection, normal)) continue;
            light_contribution(spl->getLightPos(), spl->getColor(), r->dir, normal, intersection, intersectColor, 
                               coEfficients[dif_loc], coEfficients[spec_loc], shine, dummyColor);
        }
    }

    *color = *color + *dummyColor;
    color->setMin(point(1.0,1.0,1.0));

    if(level >= rec_level) return t;


    dummyColor->setMin(point(0.0,0.0,0.0));
    refl_contribution(r->dir, intersection, normal, coEfficients[refl_loc], level, dummyColor);
    
    *color = *color + *dummyColor;
    color->setMin(point(1.0,1.0,1.0));
    return t;
}

double Prism::intersect(ray *r, point *color, int level){
    double t = -1.0;
    Object obj;
    point normal;


    {
        pair<double, char> tt[5];
        tt[0] = make_pair(a.intersect(r, color, level), 'a');
        tt[1] = make_pair(b.intersect(r, color, level), 'b');
        tt[2] = make_pair(A.intersect(r, color, level), 'A');
        tt[3] = make_pair(B.intersect(r, color, level), 'B');
        tt[4] = make_pair(C.intersect(r, color, level), 'C');

        sort(tt, tt+5);
        for(int i=0; i<5; i++){
            if(tt[i].first>0) {
                t = tt[i].first;

                if(tt[i].second == 'a') {
                    obj = a;
                    normal = point::crossUnit(a.getVertex(1) - a.getVertex(0), a.getVertex(2) - a.getVertex(0));
                }
                else if(tt[i].second == 'b') {
                    obj = b;
                    normal = point::crossUnit(b.getVertex(1) - b.getVertex(0), b.getVertex(2) - b.getVertex(0));
                }
                else if(tt[i].second == 'A') {
                    obj = A;
                    normal = point::crossUnit(A.getVertex(1) - A.getVertex(0), A.getVertex(3) - A.getVertex(0));
                }
                else if(tt[i].second == 'B') {
                    obj = B;
                    normal = point::crossUnit(B.getVertex(1) - B.getVertex(0), B.getVertex(3) - B.getVertex(0));
                }
                else if(tt[i].second == 'C') {
                    obj = C;
                    normal = point::crossUnit(C.getVertex(1) - C.getVertex(0), C.getVertex(3) - C.getVertex(0));
                }

                break;
            }
        }
        if(t < 0) return t;
    }
    
    
    if(level == 0) return t;

    point intersection = r->strt + r->dir*t;
    point intersectColor = getColorAt(intersection);
    point *dummyColor = new point(0, 0, 0);

    //  check if the normal is on the same side as the ray
    double dotProd = point::dot(r->dir, normal);
    if(dotProd > 0) normal = -normal;


    //  ambient
    *dummyColor = *dummyColor + intersectColor*coEfficients[amb_loc];
    dummyColor->setMin(point(1.0,1.0,1.0));


    for(int i=0; i<lights.size(); i++){
        PointLight *pl = dynamic_cast<PointLight*>(lights[i]);
        SpotLight *spl = dynamic_cast<SpotLight*>(lights[i]);

        if(pl != nullptr){
            
            if(check_shadow(pl->getLightPos(), intersection, normal)) continue;
            light_contribution(pl->getLightPos(), pl->getColor(), r->dir, normal, intersection, intersectColor, 
                               coEfficients[dif_loc], coEfficients[spec_loc], shine, dummyColor);
        }
        else if(spl != nullptr){
            point pos_to_intersection = point::unitPoint(intersection - spl->getLightPos());
            double angle = point::angleBetween(pos_to_intersection, spl->getDir());
            if(angle > spl->getCutoff()) continue;

            if(check_shadow(spl->getLightPos(), intersection, normal)) continue;
            light_contribution(spl->getLightPos(), spl->getColor(), r->dir, normal, intersection, intersectColor, 
                               coEfficients[dif_loc], coEfficients[spec_loc], shine, dummyColor);
        }
    }

    *color = *color + *dummyColor;
    color->setMin(point(1.0,1.0,1.0));

    if(level >= rec_level) return t;


    dummyColor->setMin(point(0.0,0.0,0.0));
    refl_contribution(r->dir, intersection, normal, coEfficients[refl_loc], level, dummyColor);
    
    *color = *color + *dummyColor;
    color->setMin(point(1.0,1.0,1.0));
    return t;
}

double General::intersect(ray *r, point *color, int level){
    double t = -1.0;
    {
        point uni_dir = r->dir;

        //  ax^2 + bx + c = 0
        double a = eqn_coEfficients[0]*uni_dir.x*uni_dir.x + eqn_coEfficients[1]*uni_dir.y*uni_dir.y + eqn_coEfficients[2]*uni_dir.z*uni_dir.z
            + eqn_coEfficients[3]*uni_dir.x*uni_dir.y + eqn_coEfficients[4]*uni_dir.x*uni_dir.z + eqn_coEfficients[5]*uni_dir.y*uni_dir.z;
        double b = 2*(eqn_coEfficients[0]*r->strt.x*uni_dir.x + eqn_coEfficients[1]*r->strt.y*uni_dir.y + eqn_coEfficients[2]*r->strt.z*uni_dir.z)
            + eqn_coEfficients[3]*(r->strt.x*uni_dir.y + r->strt.y*uni_dir.x) 
            + eqn_coEfficients[4]*(r->strt.x*uni_dir.z + r->strt.z*uni_dir.x)
            + eqn_coEfficients[5]*(r->strt.y*uni_dir.z + r->strt.z*uni_dir.y)
            + eqn_coEfficients[6]*uni_dir.x + eqn_coEfficients[7]*uni_dir.y + eqn_coEfficients[8]*uni_dir.z;
        double c = eqn_coEfficients[0]*r->strt.x*r->strt.x + eqn_coEfficients[1]*r->strt.y*r->strt.y + eqn_coEfficients[2]*r->strt.z*r->strt.z
            + eqn_coEfficients[3]*r->strt.x*r->strt.y + eqn_coEfficients[4]*r->strt.x*r->strt.z + eqn_coEfficients[5]*r->strt.y*r->strt.z
            + eqn_coEfficients[6]*r->strt.x + eqn_coEfficients[7]*r->strt.y + eqn_coEfficients[8]*r->strt.z
            + eqn_coEfficients[9];

        if(b*b < 4*a*c) return -1.0;
        else {
            double t1, t2;

            if(fabs(a) > EPS){
                t1 = (-b + sqrt(b*b - 4*a*c))/(2*a);
                t2 = (-b - sqrt(b*b - 4*a*c))/(2*a);
            }
            else{
                if(fabs(b) > EPS) t1 = -(c/b);
                else t1 = -1.0;

                t2 = t1;
            }

            if(t1 < 0 && t2 < 0) return -1.0;
            if(fabs(t1-t2) < EPS) t2 = -1.0;

            point np1 = r->strt + r->dir*t1;
            point np2 = r->strt + r->dir*t2;

            if(length != 0){
                if(t1>0 && (ref_point.x + length < np1.x || np1.x < ref_point.x)) t1 = -1;
                if(t2>0 && (ref_point.x + length < np2.x || np2.x < ref_point.x)) t2 = -1;
            }
            if(width != 0){
                if(t1>0 && (ref_point.y + width < np1.y || np1.y < ref_point.y)) t1 = -1;
                if(t2>0 && (ref_point.y + width < np2.y || np2.y < ref_point.y)) t2 = -1;
            }
            if(height != 0){
                if(t1>0 && (ref_point.z + height < np1.z || np1.z < ref_point.z)) t1 = -1;
                if(t2>0 && (ref_point.z + height < np2.z || np2.z < ref_point.z)) t2 = -1;
            }

            if(t1>0 && t2>0) t = min(t1, t2);
            else if(t1>0) t = t1;
            else if(t2>0) t = t2;
            else return min(t1,t2);
        }
    }
    


    if(level == 0) return t;

    point intersection = r->strt + r->dir*t;
    point intersectColor = getColorAt(intersection);
    point normal = getGeneralNormal(intersection, eqn_coEfficients);
    point *dummyColor = new point(0, 0, 0);

    //  check if the normal is on the same side as the ray
    double dotProd = point::dot(r->dir, normal);
    if(dotProd > 0) normal = -normal;


    //  ambient
    *dummyColor = *dummyColor + intersectColor*coEfficients[amb_loc];
    dummyColor->setMin(point(1.0,1.0,1.0));


    for(int i=0; i<lights.size(); i++){
        PointLight *pl = dynamic_cast<PointLight*>(lights[i]);
        SpotLight *spl = dynamic_cast<SpotLight*>(lights[i]);

        if(pl != nullptr){
            
            if(check_shadow(pl->getLightPos(), intersection, normal)) continue;
            light_contribution(pl->getLightPos(), pl->getColor(), r->dir, normal, intersection, intersectColor, 
                               coEfficients[dif_loc], coEfficients[spec_loc], shine, dummyColor);
        }
        else if(spl != nullptr){
            point pos_to_intersection = point::unitPoint(intersection - spl->getLightPos());
            double angle = point::angleBetween(pos_to_intersection, spl->getDir());
            if(angle > spl->getCutoff()) continue;

            if(check_shadow(spl->getLightPos(), intersection, normal)) continue;
            light_contribution(spl->getLightPos(), spl->getColor(), r->dir, normal, intersection, intersectColor, 
                               coEfficients[dif_loc], coEfficients[spec_loc], shine, dummyColor);
        }
    }

    *color = *color + *dummyColor;
    color->setMin(point(1.0,1.0,1.0));

    if(level >= rec_level) return t;


    dummyColor->setMin(point(0.0,0.0,0.0));
    refl_contribution(r->dir, intersection, normal, coEfficients[refl_loc], level, dummyColor);
    
    *color = *color + *dummyColor;
    color->setMin(point(1.0,1.0,1.0));
    return t;
}

double Floor::intersect(ray *r, point *color, int level){
    double t = -1.0;
    {
        point uni_dir = r->dir;

        if(uni_dir.z == 0) return -1.0;
        else {
            t = -(r->strt.z / uni_dir.z);
            point newPoint = r->strt + uni_dir*t;

            if(t<0) return -1;
            if(newPoint.x > -ref_point.x || newPoint.x < ref_point.x) return -1.0;
            else if(newPoint.y > -ref_point.y || newPoint.y < ref_point.y) return -1.0;
        }
    }
    
    if(level == 0) return t;

    point intersection = r->strt + r->dir*t;
    point intersectColor = getColorAt(intersection);
    point normal = point(0,0,1);
    point *dummyColor = new point(0, 0, 0);

    //  check if the normal is on the same side as the ray
    double dotProd = point::dot(r->dir, normal);
    if(dotProd > 0) normal = -normal;


    //  ambient
    *dummyColor = *dummyColor + intersectColor*coEfficients[amb_loc];
    dummyColor->setMin(point(1.0,1.0,1.0));


    for(int i=0; i<lights.size(); i++){
        PointLight *pl = dynamic_cast<PointLight*>(lights[i]);
        SpotLight *spl = dynamic_cast<SpotLight*>(lights[i]);

        if(pl != nullptr){
            
            if(check_shadow(pl->getLightPos(), intersection, normal)) continue;
            light_contribution(pl->getLightPos(), pl->getColor(), r->dir, normal, intersection, intersectColor, 
                               coEfficients[dif_loc], coEfficients[spec_loc], shine, dummyColor);   
        }
        else if(spl != nullptr){
            point pos_to_intersection = point::unitPoint(intersection - spl->getLightPos());
            double angle = point::angleBetween(pos_to_intersection, spl->getDir());
            if(angle > spl->getCutoff()) continue;

            if(check_shadow(spl->getLightPos(), intersection, normal)) continue;
            light_contribution(spl->getLightPos(), spl->getColor(), r->dir, normal, intersection, intersectColor, 
                               coEfficients[dif_loc], coEfficients[spec_loc], shine, dummyColor);
        }
    }

    *color = *color + *dummyColor;
    color->setMin(point(1.0,1.0,1.0));

    if(level >= rec_level) return t;


    dummyColor->setMin(point(0.0,0.0,0.0));
    refl_contribution(r->dir, intersection, normal, coEfficients[refl_loc], level, dummyColor);
    
    *color = *color + *dummyColor;
    color->setMin(point(1.0,1.0,1.0));
    return t;
}




point getGeneralNormal(point intersect, double coEff[10]){
    double x = 2*coEff[0]*intersect.x + coEff[3]*intersect.y + coEff[4]*intersect.z + coEff[6];
    double y = 2*coEff[1]*intersect.y + coEff[3]*intersect.x + coEff[5]*intersect.z + coEff[7];
    double z = 2*coEff[2]*intersect.z + coEff[4]*intersect.x + coEff[5]*intersect.y + coEff[8];

    return point::unitPoint(point(x,y,z));
}

bool check_shadow(point l_pos, point intersectionPoint, point normal){
    ray *light_ray = new ray(l_pos, intersectionPoint - l_pos, point(0,0,0));
    double t = 1e9;

            double dotV = point::dot(-light_ray->dir, normal);
            if(dotV < 0) return true;

    for(int k=0; k<objects.size(); k++){
        double ret = objects[k]->intersect(light_ray, new point(0,0,0), 0);        //  color determine na kore tmin
        if(ret < 0) continue;

        if(ret < t) t = ret;
    }

    double dist = point::modulousPoint(l_pos - intersectionPoint);

    if(fabs(dist-t) < EPS) return false;
    else return true;
}

void light_contribution(point l_pos, point l_color, point ray_dir, point normal, point intersect, point intersectColor, double diff, double spec, int shine, point *color){
    
    point light_ray = point::unitPoint(intersect-l_pos);
    point refl_ray = getReflected(light_ray, normal);
    
    //  diffuse
    double lamb = point::dot(point::unitPoint(normal), point::unitPoint(-light_ray));
    lamb = max(lamb, 0.0);
    *color = *color + l_color*diff*lamb*intersectColor;
    color->setMin(point(1.0,1.0,1.0));
        
    //  specular
    double phongV = point::dot(point::unitPoint(refl_ray), point::unitPoint(-ray_dir));
    phongV = pow(max(phongV, 0.0), shine);
    *color = *color + l_color*spec*phongV*intersectColor;
    color->setMin(point(1.0,1.0,1.0));

}

point getReflected(point ray_dir, point normal){
    point refl_ray = ray_dir - normal*2.0*point::dot(ray_dir, normal);
    refl_ray = point::unitPoint(refl_ray);

    return refl_ray;
}

void refl_contribution(point ray_dir, point intersect, point normal, double refl, int lv, point *color){

    point refl_dir = getReflected(ray_dir, normal);
    ray *refl_ray = new ray(intersect+refl_dir*epsilon, refl_dir, point(0,0,0));

    double tMin = 1e9;
    double nearest = -1;

    point *col = new point(0,0,0);

    for(int k=0; k<objects.size(); k++){
        double ret = objects[k]->intersect(refl_ray, col, 0);        //  color determine na kore tmin
        if(ret < 0) continue;
        if(ret < tMin){
            tMin = ret;
            nearest = k;
        }
    }
    if(nearest != -1) objects[nearest]->intersect(refl_ray, color, lv+1); 
    *color = *color*refl; 
}
            


#endif