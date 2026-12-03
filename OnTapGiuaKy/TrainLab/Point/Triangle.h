#ifndef TRIANGLE_H
#define TRIANGLE_H
#include <vector>
#include "Point.h"

class Triangle{
private:
    Point *_a;
    Point *_b;
    Point *_c;
public:
    Triangle();
    Triangle(const Point *a, const Point *b, const Point *c);
    Triangle(const Triangle &other);
    Triangle& operator = (const Triangle &other);
    ~Triangle();

    std::vector<double> getThreeLengthEdge() const;
    Point *GetCentroid() const;
    std::vector<Point*> getThreePoint() const;
    double Perimeter() const;
    double Area() const;
};
#endif