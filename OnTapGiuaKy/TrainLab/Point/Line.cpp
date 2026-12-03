#include "Line.h"
#include <cmath>
Line::Line(){
    _start = new Point(0, 0);
    _end = new Point(0, 0);
}
Line::Line(const Point *a, const Point *b){
    _start = (a != nullptr) ? new Point(*a) : new Point(0, 0);
    _end = (b != nullptr) ? new Point(*b) : new Point(0, 0);
}
Line::Line(const Line &other){
    _start = new Point(*other._start);
    _end = new Point(*other._end);
}
Line& Line::operator = (const Line &other){
    if (this != &other){
        Point *newStart = new Point(*other._start);
        Point *newEnd = new Point(*other._end);
        delete _start;
        delete _end;
        _start = newStart;
        _end = newEnd;
    }
    return *this;
}
Line::~Line(){
    if (_start != nullptr){
        _start -> SetX(0);
        _start -> SetY(0);
    }
    if (_end != nullptr) {
        _end -> SetX(0);
        _end -> SetY(0);
    }
    delete _start;
    delete _end;
    _start = nullptr;
    _end = nullptr;
}

Point* Line::getStart() const{
    return _start;
}
Point* Line::getEnd() const{
    return _end;
}

double Line::Length() const{
    double dx = static_cast<double>(_end -> X()) - _start -> X();
    double dy = static_cast<double>(_end -> Y()) - _start -> Y();
    return std::sqrt(dx * dx + dy * dy);
}