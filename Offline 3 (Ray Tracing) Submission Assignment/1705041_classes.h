#ifndef _HEADER_H_
#define _HEADER_H_

#include <math.h>
#include <stdlib.h>
#include <ostream>
#include <stdio.h>
#include <math.h>
using namespace std;


double roundTill(double x, double till);

struct point{ 
    double x,y,z;
    point();
    point(double a, double b, double c);
    point operator- ();
    point operator+ (double k);
    point operator+ (point p);
    point operator+= (point p);
    point operator- (point p);
    point operator* (double k);
    point operator* (point p);
    point operator/ (double k);
    point operator= (const point &pp);
    bool operator== (point p);

    void setMin(point p);
    void print(ostream &os);

    static double modulousPoint(point a);
    static point unitPoint(point a);
    static double dot(point a, point b);
    static point cross(point a, point b);
    static point crossUnit(point a, point b);
    static double angleBetween(point a, point b);
    static point toPoint(point strt, point dir, double len);
    static point rotateVec(double angle, point a, point a_t);
    static point rotateVec3d(double angle, point vec, point wrt);
};

struct ray{
    point strt;
    point dir;
    point col;

    ray();
    ray(point strt, point dir, point col);

    void print(ostream &os);
    void draw();
};

class Matrix{
    int r;
    int c;
    double **arr;

    static void printDouble(const double &v);
public:
    static int len;
    static int intLen;
    static int fracLen;
    static long long fracMult;
    static void initiate();

    Matrix();
    Matrix(int r, int c);
    Matrix(int r, int c, double **arr);
    Matrix(const Matrix &m);

    ~Matrix();

    int getR();
    int getC();
    double **getArr();
    double getVal(int r, int c);
    void print();

    void setRC(int r, int c);
    void setMatrix(const Matrix &m);
    void setVal(int r, int c, double v);

    Matrix operator= (const Matrix &m);
    Matrix operator+ (const Matrix &m);
    Matrix operator+ (double k);
    Matrix operator- (const Matrix &m);
    Matrix operator- (double k);
    Matrix operator* (const Matrix &m);
    Matrix operator* (double k);
    Matrix operator/ (double k);

    void normalize(int r_t, int c_t);
    double getCofactor(int r_t, int c_t);
    double getDeterminant();
    static Matrix getIdentity(int r);

    static Matrix copyPoint(point p);
    void copyPointToRow(int row, point p);
    void copyPointToColumn(int col, point p);
};

class Object {

protected:
    point ref_point;                            // should have x, y, z
    double height, width, length;
    point col;                                  // should have r, g, b
    int shine;                                  // exponent term of specular component

    double coEfficients[5];                     // ambient, diffuse, specular, reflection, refraction coefficients
    double ref_coEfficients[7];                 // refraction indexes
    double eqn_coEfficients[10];                // equation coefficients
    
public:
    Object();
    Object(point ref_point, double height, double width, double length, point col, int shine, double *coEfficients, double *refCoEfficients, double *eqnCoEfficients);
    virtual void draw() {}
    virtual double intersect(ray *r, point *color, int level) { return -1.0; }
    virtual void print(ostream &os) {}

    void setRefPoint(point p);
    void setColor(point c);
    void setHeight(double h);
    void setWidth(double w);
    void setLength(double l);
    void setShine(int s);
    void setCoEfficients(double *coEfficients);
    void setRefCoEfficients(double *refCoEfficients);
    void setEqnCoEfficients(double *eqnCoEfficients);
    void setCoEfficients(double val, int loc);
    void setRefCoEfficients(double val, int loc);
    void setEqnCoEfficients(double val, int loc);

    point getRefPoint();
    point getColor();
    virtual point getColorAt(point loc);
    double getHeight();
    double getWidth();
    double getLength();
    int getShine();
    double *getCoEfficients();
    double *getRefCoEfficients();
    double *getEqnCoEfficients();
    double getCoEfficients(int loc);
    double getRefCoEfficients(int loc);
    double getEqnCoEfficients(int loc);
};

class Sphere : public Object{
public:
    Sphere();
    Sphere(point c, double r, point col, double *coEfficients, int shine);
    void draw();
    double intersect(ray *r, point *color, int level);
    void print(ostream &os);

    void setCenter(point c);
    void setRadius(double r);

    point getCenter();
    double getRadius();
};

class Triangle : public Object{
protected:
    point v[3];
public:
    Triangle();
    Triangle(point v[3], point col, double *coEfficients, int shine);
    void draw();
    double intersect(ray *r, point *color, int level);
    void print(ostream &os);

    void setVertex(point v[3]);
    void setVertex(point v, int loc);

    point getVertex(int loc);
    point *getVertex();
};

class RectangleC : public Object{
protected:
    point v[4];
public:
    RectangleC();
    RectangleC(point v[4], point col, double *coEfficients, int shine);
    void draw();
    double intersect(ray *r, point *color, int level);
    void print(ostream &os);

    void setVertex(point v[4]);
    void setVertex(point v, int loc);

    point getVertex(int loc);
    point *getVertex();
};

class Prism : public Object{
protected:
    Triangle a,b;
    RectangleC A,B,C;
public:
    Prism();
    Prism(point v1[3], double dist, point col, double *coEfficients, double *ref_coEfficients, int shine);
    void draw();
    double intersect(ray *r, point *color, int level);
    void print(ostream &os);

    void setTriangleA(Triangle a);
    void setTriangleB(Triangle b);
    void setRectangleA(RectangleC A);
    void setRectangleB(RectangleC B);
    void setRectangleC(RectangleC C);


    Triangle getTriangleA();
    Triangle getTriangleB();    
    RectangleC getRectangleA();
    RectangleC getRectangleB();
    RectangleC getRectangleC();
};

class General : public Object{
public:
    General();
    General(double *eqnCoEfficients, point refPoint, double length, double width, double height, point col, double *coEfficients, int shine);
    void draw();
    double intersect(ray *r, point *color, int level);
    void print(ostream &os);
};

class Floor: public Object{
public:
    Floor();
    Floor(double floorWidth, double tileWidth);
    point getColorAt(point loc);

    void draw();
    double intersect(ray *r, point *color, int level);
    void print(ostream &os);
};

class Light {
protected:
    point light_pos;
    point color;    
    
public:
    Light();
    Light(point light_pos, point color);

    void setLightPos(point p);
    void setColor(point c);

    point getLightPos();
    point getColor();

    virtual void print(ostream &os) {}
    virtual void draw() {}
};

class PointLight : public Light{
public:
    PointLight(point light_pos, point color);
    void print(ostream &os);
    void draw();
};

class SpotLight : public Light{
    point dir;
    double cutoff;
public:
    SpotLight(point light_pos, point color, point dir, double cutoff);
    void print(ostream &os);
    void draw();

    void setDir(point d);
    void setCutoff(double c);

    point getDir();
    double getCutoff();
};


//  OPENGL CUSTOM

void drawAxesFunc(bool drawAxes);
void drawGridFunc(bool drawGrid);
void draw3dGridFunc(bool draw3dGrid);

void drawPoint(point p, point col);
void drawLine(point dir, point mid, point col, double len);
void drawSquare(double hlfLen, point midPoint, point axisW, point axisL, point col);
void drawRectangle(double hlfWLen, double hlfLen, point midPoint, point axisW, point axisL, point col);
void drawCube(double hfLen, point midPoint, point midAxis, point leftAxis, point col[]);
void drawCircle(double rad, point c, point axisW, point axisL, point col, int slices);
void drawPartCircle(double angXYL, double angXYH, double rad, point c, point axisW, point axisL, point col, int slices);
void drawSphere(double rad, point c, point col, int slices, int stacks);
void drawPartSphere(double angXYL, double angXYH, double angXZL, double angXZH, double rad, point c, point col, int slices, int stacks);
void drawCylinder(double h, double r, point strt, point axis, point col, int slices, int stacks);
void drawPartCylinder(double angXYL, double angXYH, double h, double r, point strt, point axis, point col, int slices, int stacks);
void drawCylinderFromMid(double h, double r, point center, point axis, point col, int slices, int stacks);
void drawPartCylinderFromMid(double angXYL, double angXYH, double h, double r, point center, point axis, point col, int slices, int stacks);
void drawEllipse(double a, double b, point c, point axisA, point axisB, point col, int slices);
void drawPartEllipse(double angXYL, double angXYH, double a, double b, point c, point axisA, point axisB, point col, int slices);
void drawCone(double angle, double h, point strt, point axis, point col, int slices, int stacks);



//  INTERSECTIONS

point getReflected(point ray_dir, point normal);
point getGeneralNormal(point intersect, double coEff[10]);
bool check_shadow(point l_pos, point intersectionPoint, point normal);
void refl_contribution(point ray_dir, point intersect, point normal, double refl, int lv, point *color);
void light_contribution(point l_pos, point l_color, point ray_dir, point normal, point intersect, point intersectColor, double diff, double spec, int shine, point *color);


#endif