#ifndef _POINT_H_
#define _POINT_H_

class Point{
    double x, y, z;

    static void printDouble(const double &v);
public:
    static int len;
    static int intLen;
    static int fracLen;
    static long long fracMult;
    static void initiate();

    Point();
    Point(double x, double y, double z);
    Point(const Point &pp);

    Point operator= (const Point &pp);
    Point operator+ (double k);
    Point operator+ (const Point &pp);
    Point operator- ();
    Point operator- (double k);
    Point operator- (const Point &pp);
    Point operator* (double k);
    Point operator/ (double k);

    ~Point();

    double getX();
    double getY();
    double getZ();

    void setX(double x);
    void setY(double y);
    void setZ(double z);

    void print();

    static double modulus(const Point &pp);
    static Point unitPoint(const Point &pp);
    static double dotMultiply(const Point &a, const Point &b);
    static Point crossMultiply(const Point &a, const Point &b);
    static Point crossUnit(const Point &a, const Point &b);
    static double angleBetween(const Point &a, const Point &b);
    static Point rotate2d(double angle, const Point &v, const Point &v_t);
    static Point rotate3d(double angle, const Point &v, const Point &a);     //  rotate v around axis a


};


#endif
