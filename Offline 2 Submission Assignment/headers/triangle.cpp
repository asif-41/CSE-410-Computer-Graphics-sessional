#ifndef _TRIANGLE_CPP_
#define _TRIANGLE_CPP_

#include "triangle.h"

#include "point.h"
#include <stdio.h>



//  CONSTRUCTORS

Triangle::Triangle() {
    A = Point();
    B = Point();
    C = Point();
}

Triangle::Triangle(Point A, Point B, Point C){
    this->A = A;
    this->B = B;
    this->C = C;
}

Triangle::Triangle(const Triangle &t){
    this->A = t.A;
    this->B = t.B;
    this->C = t.C;
}

Triangle::~Triangle() {}






Triangle Triangle::operator= (const Triangle &t){
    this->A = t.A;
    this->B = t.B;
    this->C = t.C;

    return *this;
}




//  GETTERS and SETTERS

Point Triangle::getA() { return A; }
Point Triangle::getB() { return B; }
Point Triangle::getC() { return C; }

void Triangle::setA(Point a) { this->A = a; }
void Triangle::setB(Point b) { this->B = b; }
void Triangle::setC(Point c) { this->C = c; }

void Triangle::print() {
    printf("A");
    A.print();
    printf("B");
    B.print();
    printf("C");
    C.print();
    printf("\n");
}


#endif
