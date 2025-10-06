#ifndef _POINT_CPP_
#define _POINT_CPP_

#include "point.h"
#include <stdio.h>
#include <math.h>
#include <iostream>
#include <iomanip>
using namespace std;

#define pi acos(-1.0)
#define EPS 1e-10



//  CONSTRUCTORS

int Point::intLen = 4;
int Point::fracLen = 8;
int Point::len = Point::intLen + Point::fracLen + 4 + 1;
long long Point::fracMult = 100000000;

void Point::initiate(){
    len = Point::intLen + Point::fracLen + 4 + 1;
    fracMult = 1;
    for(int i=0; i<fracLen; i++) fracMult *= 10;
}

Point::Point() { x=0, y=0, z=0; }

Point::Point(double x, double y, double z){
    this->x = x;
    this->y = y;
    this->z = z;
}
Point::Point(const Point &pp){
    this->x = pp.x;
    this->y = pp.y;
    this->z = pp.z;
}

Point::~Point() {}










//  OPERATORS

Point Point::operator= (const Point &pp){
    this->x = pp.x;
    this->y = pp.y;
    this->z = pp.z;

    return *this;
}

Point Point::operator+ (double k){
    Point ret(0,0,0);
    ret.x = x + k;
    ret.y = y + k;
    ret.z = z + k;

    return ret;
}

Point Point::operator+ (const Point &pp){
    Point ret(0,0,0);
    ret.x = x + pp.x;
    ret.y = y + pp.y;
    ret.z = z + pp.z;

    return ret;
}

Point Point::operator- (){
    Point ret(0,0,0);
    ret.x = -x;
    ret.y = -y;
    ret.z = -z;

    return ret;
}

Point Point::operator- (double k){
    Point ret(0,0,0);
    ret.x = x - k;
    ret.y = y - k;
    ret.z = z - k;

    return ret;
}

Point Point::operator- (const Point &pp){
    Point ret(0,0,0);
    ret.x = x - pp.x;
    ret.y = y - pp.y;
    ret.z = z - pp.z;

    return ret;
}

Point Point::operator* (double k){
    Point ret(0,0,0);
    ret.x = x*k;
    ret.y = y*k;
    ret.z = z*k;

    return ret;
}

Point Point::operator/ (double k){

    if(k == 0) k = 1;

    Point ret(0,0,0);
    ret.x = x/k;
    ret.y = y/k;
    ret.z = z/k;

    return ret;
}











//  GETTERS and SETTERS

void Point::printDouble(const double &v){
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

double Point::getX() { return x; }
double Point::getY() { return y; }
double Point::getZ() { return z; }

void Point::setX(double x) { this->x = x; }
void Point::setY(double y) { this->y = y; }
void Point::setZ(double z) { this->z = z; }

void Point::print() {
    printf("( x, y, z ) -> ( ");
    printDouble(x);
    printf(" , ");
    printDouble(y);
    printf(" , ");
    printDouble(z);
    printf(" )\n");
}










//  OTHER FUNCTIONS

double Point::modulus(const Point &pp){
    double ret = sqrt(pp.x*pp.x + pp.y*pp.y + pp.z*pp.z);
    return ret;
}

Point Point::unitPoint(const Point &pp){
    double r = Point::modulus(pp);
    Point ret = pp;
    return ret/r;
}

double Point::dotMultiply(const Point &a, const Point &b){
    double ret = (a.x*b.x + a.y*b.y + a.z*b.z);
    return ret;
}

Point Point::crossMultiply(const Point &a, const Point &b){
    Point ret;
    ret.x = (a.y*b.z - a.z*b.y);
    ret.y = -(a.x*b.z - a.z*b.x);
    ret.z = (a.x*b.y - a.y*b.x);
    return ret;
}

Point Point::crossUnit(const Point &a, const Point &b){
    Point ret = crossMultiply(a, b);
    return unitPoint(ret);
}

double Point::angleBetween(const Point &a, const Point &b){
    double k = dotMultiply(unitPoint(a), unitPoint(b));
    double ret = acos(k)*(180.0 / pi);
    return ret;
}

Point Point::rotate2d(double angle, const Point &v, const Point &v_t){
    Point v_temp = unitPoint(v);
    Point v_t_temp = unitPoint(v_t);
    double a_temp = angle*pi/180.0;

    double d = dotMultiply(v_temp, v_t_temp);
    if(! (fabs(d) < EPS) ) {
        printf("Invalid vector input in rotate2d\n");
        return Point(0,0,0);
    }

    Point ret = v_temp*cos(a_temp) + v_t_temp*sin(a_temp);
    return unitPoint(ret)*modulus(v);
}

Point Point::rotate3d(double angle, const Point &v, const Point &a){
    Point a_temp = a;
    Point v_temp = v;

    double v_on_a_len = dotMultiply(v_temp, unitPoint(a_temp));
    Point v_on_a = unitPoint(a_temp) * v_on_a_len;

    Point a_cross_v = crossUnit(a_temp, v_temp);
    Point v_on_a_t = crossUnit(a_cross_v, a_temp);  //  unit

    double dot = dotMultiply(v_temp, v_on_a_t);
    v_on_a_t = v_on_a_t * dot;

    Point new_v_on_a_t = rotate2d(angle, v_on_a_t, a_cross_v);
    return v_on_a + new_v_on_a_t;
}

#endif
