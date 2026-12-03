#include "Circle.h"
#include <cmath>
#include <stdexcept>

namespace {
    constexpr double PI = 3.14159265358979323846;
}
Circle::Circle(){
    center = new Point(0, 0);
    R = 1.0;
}
Circle::Circle(double R){
    if (R <= 0){
        throw std::invalid_argument("Ban kinh phai lon hon 0");
    }
    center = new Point(0, 0);
    this -> R = R;
}
Circle::Circle(const Point *c, double R){
    if (c == nullptr || R <= 0){
        throw std::invalid_argument("Tham so khong hop le!");
    }
    center = new Point(*c);
    this -> R = R;
}
Circle::Circle(const Circle &other){
    this -> center = new Point(*other.center);
    this -> R = other.R;
}
Circle& Circle::operator = (const Circle &other){
    if (this != &other){
        Point *newCenter = new Point(*other.center);
        delete center;
        center = newCenter;
        this -> R = other.R;
    }
    return *this;
}
Circle::~Circle(){
    if (center != nullptr){
        center -> SetX(0);
        center -> SetY(0);
    }
    R = 0;
    delete center;
    center = nullptr;
}

Point *Circle::getCenter() const{
    return center;
}
double Circle::getRadius() const{
    return R;
}
double Circle::Perimeter() const{
    return 2 * R * PI;
}
double Circle::Area() const{
    return R * R * PI;
}