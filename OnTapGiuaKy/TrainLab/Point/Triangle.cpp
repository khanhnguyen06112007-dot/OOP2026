#include "Triangle.h"
#include "Line.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
Triangle::Triangle(){
    _a = new Point(0, 0);
    _b = new Point(0, 0);
    _c = new Point(0, 0);
}

Triangle::Triangle(const Point *a, const Point *b, const Point *c){
    if (a == nullptr || b == nullptr || c == nullptr){
        throw std::invalid_argument("Point mustn't be null");
    }
    _a = new Point(*a);
    _b = new Point(*b);
    _c = new Point(*c);
}

Triangle::Triangle(const Triangle &other){
    _a = new Point(*other._a);
    _b = new Point(*other._b);
    _c = new Point(*other._c);
}

Triangle& Triangle::operator = (const Triangle &other){
    if (this != &other){
        Point *newA = new Point(*other._a);
        Point *newB = new Point(*other._b);
        Point *newC = new Point(*other._c);
        delete _a;
        delete _b;
        delete _c;
        _a = newA;
        _b = newB;
        _c = newC;
    }
    return *this;
}
    
Triangle::~Triangle(){
    if (_a != nullptr){
        _a -> SetX(0);
        _a -> SetY(0);
    }
    if (_b != nullptr){
        _b -> SetX(0);
        _b -> SetY(0);
    }
    if (_c != nullptr){
        _c -> SetX(0);
        _c -> SetY(0);
    }
    delete _a;
    delete _b;
    delete _c;
    _a = nullptr;
    _b = nullptr;
    _c = nullptr;
}

std::vector<double> Triangle::getThreeLengthEdge() const{
    Line x(_a, _b);
    Line y(_a, _c);
    Line z(_b, _c);
    std::vector<double> res;
    res.push_back(x.Length());
    res.push_back(y.Length());
    res.push_back(z.Length());
    return res;
}
Point* Triangle::GetCentroid() const{
    Point *res = new Point(0, 0);
    res -> SetX((_a -> X() + _b -> X() + _c -> X()) / 3.0);
    res -> SetY((_a -> Y() + _b -> Y() + _c -> Y()) / 3.0);
    return res;
}
std::vector<Point*> Triangle::getThreePoint() const{
    std::vector<Point*>res;
    res.push_back(_a);
    res.push_back(_b);
    res.push_back(_c);
    return res;
}
double Triangle::Perimeter() const{
    std::vector<double> res = getThreeLengthEdge();
    double L = res[0] + res[1] + res[2];
    return L;
}

double Triangle::Area() const{
    std::vector<double> res = getThreeLengthEdge();
    double p = (res[0] + res[1] + res[2]) / 2.0;
    double squared = p * (p - res[0]) * (p - res[1]) * (p - res[2]);
    return std::sqrt(std::max(0.0, squared));
}