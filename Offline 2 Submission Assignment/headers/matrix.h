#ifndef _MATRIX_H_
#define _MATRIX_H_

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

    static Matrix copyPoint(Point p);
    void copyPointToRow(int row, Point p);
    void copyPointToColumn(int col, Point p);
};

#endif
