#ifndef _TRIANGLE_H_
#define _TRIANGLE_H_

#include "point.h"

class Triangle{
    Point A, B, C;
public:
    Triangle();
    Triangle(Point A, Point B, Point C);
    Triangle(const Triangle &t);

    ~Triangle();

    Triangle operator= (const Triangle &t);

    Point getA();
    Point getB();
    Point getC();

    void setA(Point a);
    void setB(Point b);
    void setC(Point c);

    void print();
};


#endif
