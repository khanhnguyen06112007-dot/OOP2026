#include "Rectangle.h"
#include "Line.h"
#include <stdexcept>
Rectangle::Rectangle(){
    _topLeft = new Point(0, 0);
    _bottomRight = new Point(0, 0);
}

Rectangle::Rectangle(const Point *topleft, const Point *bottomright){
    if (topleft == nullptr || bottomright == nullptr){
        throw std::invalid_argument("Invalid point");
    }
    _topLeft = new Point(*topleft);
    _bottomRight = new Point(*bottomright);
}

Rectangle::Rectangle(const Rectangle &other){
    _topLeft = new Point(*other._topLeft);
    _bottomRight = new Point(*other._bottomRight);
}

Rectangle& Rectangle::operator = (const Rectangle &other){
    if (this != &other){
        Point *newTopLeft = new Point(*other._topLeft);
        Point *newBottomRight = new Point(*other._bottomRight);
        delete _topLeft;
        delete _bottomRight;
        _topLeft = newTopLeft;
        _bottomRight = newBottomRight;
    }
    return *this;
}

Rectangle::~Rectangle(){
    if (_topLeft != nullptr){
        _topLeft -> SetX(0);
        _topLeft -> SetY(0);
    }
    if (_bottomRight != nullptr){
        _bottomRight -> SetX(0);
        _bottomRight -> SetY(0);
    }
    delete _topLeft;
    delete _bottomRight;
    _topLeft = nullptr;
    _bottomRight = nullptr;
}

Point* Rectangle::getTopLeft() const{
    return _topLeft;
}

Point *Rectangle::getBottomRight() const{
    return _bottomRight;
}

double Rectangle::getWidth() const{
    Point p1(*_topLeft);
    Point p2(_bottomRight -> X(), _topLeft -> Y());
    Line x(&p1, &p2);
    return x.Length();
}

double Rectangle::getHeight() const{
    Point p1(*_topLeft);
    Point p2(_topLeft -> X(), _bottomRight -> Y());
    Line x(&p1, &p2);
    return x.Length();
}

double Rectangle::Perimeter() const{
    double w = this -> getWidth();
    double h = this -> getHeight();
    return 2 * (w + h);
}

double Rectangle::Area() const{
    double w = this -> getWidth();
    double h = this -> getHeight();
    return w * h;
}


