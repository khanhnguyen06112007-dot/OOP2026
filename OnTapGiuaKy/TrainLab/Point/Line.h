#ifndef LINE_H
#define LINE_H
#include "Point.h"
class Line{
private:
    Point *_start;
    Point *_end;
public:
    Line();
    Line(const Point *a, const Point *b);
    Line(const Line &other);
    Line& operator = (const Line &other);
    ~Line();

    Point* getStart() const;
    Point* getEnd() const;
    double Length() const;
};
#endif