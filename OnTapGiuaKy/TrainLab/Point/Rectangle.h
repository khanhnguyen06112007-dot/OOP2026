#ifndef RECTANGLE_H
#define RECTANGLE_H
#include "Point.h"
class Rectangle{
private:
    Point *_topLeft;
    Point *_bottomRight;
public:
    Rectangle();
    Rectangle(const Point *topleft, const Point *bottomright);
    Rectangle(const Rectangle &other);
    Rectangle& operator = (const Rectangle &other);
    ~Rectangle();

    Point *getTopLeft() const;
    Point *getBottomRight() const;
    double getWidth() const;
    double getHeight() const;
    double Perimeter() const;
    double Area() const;
};
#endif