#ifndef CIRCLE_H
#define CIRCLE_H
#include "Point.h"
class Circle{
private:
    Point *center;
    double R;
public:
    Circle();
    Circle(double R);
    Circle(const Point *c, double R);
    Circle(const Circle &other);
    Circle& operator = (const Circle &other);
    ~Circle();

    Point *getCenter() const;
    double getRadius() const;
    double Perimeter() const;
    double Area() const;
};
#endif