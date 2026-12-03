#ifndef POINT_H
#define POINT_H
class Point{
private:
    float _x;
    float _y;
public:
    Point();
    Point(float x, float y);
    Point(const Point &other);
    Point& operator = (const Point &other);
    ~Point();
    
    float X() const;
    float Y() const;
    void SetX(float X);
    void SetY(float Y);
};
#endif