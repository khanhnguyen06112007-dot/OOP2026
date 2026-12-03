#ifndef FRACTION_H
#define FRACTION_H
#include <iostream>
class Fraction{
private:
    long long m_num;
    long long m_den;
    void simplify();
public:
    Fraction();
    Fraction(long long num, long long den);
    Fraction(const Fraction &other);
    Fraction& operator = (const Fraction &other);
    ~Fraction();

    long long getNum() const;
    long long getDen() const;
    void setNum(long long num);
    void setDen(long long den);
    
    Fraction inverse() const;
    Fraction operator + (const Fraction &other);
    Fraction operator - (const Fraction &other);
    Fraction operator * (const Fraction &other);
    Fraction operator / (const Fraction &other);

    bool operator == (const Fraction &other);
    bool operator != (const Fraction &other);
    bool operator < (const Fraction &other);
    bool operator > (const Fraction &other);
    bool operator >= (const Fraction &other);
    bool operator <= (const Fraction &other);
    
    friend std::istream& operator >> (std::istream &in, Fraction &f);
    friend std::ostream& operator << (std::ostream &out, const Fraction &f);
};
#endif