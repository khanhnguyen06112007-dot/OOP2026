#include "Fraction.h"
#include <stdexcept>
#include <iostream>
#include <stdexcept>
long long gcd(long long a, long long b){
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while(b){
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}
void Fraction::simplify(){
    if (m_num == 0){
        m_den = 1;
        return;
    }
    long long GCD = gcd(this -> m_num, this -> m_den);
    this -> m_num /= GCD;
    this -> m_den /= GCD;
    if (m_den < 0){
        m_num = -m_num;
        m_den = -m_den;
    }
}
Fraction::Fraction(){
    m_num = 0;
    m_den = 1;
}
Fraction::Fraction(long long num, long long den){
    if (den == 0){
        throw std::invalid_argument("Mau so phai khac 0");
    }    
    m_num = num;
    m_den = den;
    this -> simplify();
}
Fraction::Fraction(const Fraction &other){
    this -> m_num = other.m_num;
    this -> m_den = other.m_den;
}
Fraction& Fraction::operator = (const Fraction &other){
    if (this != &other){
        m_num = other.m_num;
        m_den = other.m_den;
    }
    return *this;
}
Fraction::~Fraction(){}

long long Fraction::getNum() const{
    return m_num;
}
long long Fraction::getDen() const{
    return m_den;
}
void Fraction::setNum(long long num){
    m_num = num;
    this -> simplify();
}
void Fraction::setDen(long long den){
    if (den == 0){
        throw std::invalid_argument("Mau so phai khac 0");
    }
    m_den = den;
    this -> simplify();
}
Fraction Fraction::inverse() const{
    if (m_num == 0){
        throw std::invalid_argument("Khong the nghich dao");
    }
    Fraction x(this -> m_den, this -> m_num);
    x.simplify();
    return x;
}
Fraction Fraction::operator + (const Fraction &other){
    Fraction res(this -> m_num * other.m_den + this -> m_den * other.m_num, this -> m_den * other.m_den);
    res.simplify();
    return res;
}
Fraction Fraction::operator - (const Fraction &other){
    Fraction res(this -> m_num * other.m_den - this -> m_den * other.m_num, this -> m_den * other.m_den);
    res.simplify();
    return res;
}
Fraction Fraction::operator * (const Fraction &other){
    Fraction res(this -> m_num * other.m_num, this -> m_den * other.m_den);
    res.simplify();
    return res;
}
Fraction Fraction::operator / (const Fraction &other){
    if (other.m_num == 0){
        throw std::invalid_argument("Khong the chia cho 0");
    }
    Fraction res = (*this) * other.inverse();
    return res;
}

bool Fraction::operator == (const Fraction &other){
    long long res1 = 1ll * this -> m_num * other.m_den;
    long long res2 = 1ll * this -> m_den * other.m_num;
    return (res1 == res2);
}
bool Fraction::operator != (const Fraction &other){
    return !(*this == other);
}
bool Fraction::operator < (const Fraction &other){
    long long res1 = 1ll * this -> m_num * other.m_den;
    long long res2 = 1ll * this -> m_den * other.m_num;
    return (res1 < res2);
}
bool Fraction::operator > (const Fraction &other){
    long long res1 = 1ll * this -> m_num * other.m_den;
    long long res2 = 1ll * this -> m_den * other.m_num;
    return (res1 > res2);
}
bool Fraction::operator >= (const Fraction &other){
    return !(*this < other);
}
bool Fraction::operator <= (const Fraction &other){
    return !(*this > other);
}

std::istream& operator >> (std::istream &in, Fraction &f){
    int num;
    while(true){
        if (in >> num){
            f.m_num = num;
            break;
        }
        else{
            in.clear();
            in.ignore();
        }
    }
    while(true){
        if (in >> num && num != 0){
            f.m_den = num;
            break;
        }
        else{
            in.clear();
            in.ignore();
        }
    }
    f.simplify();
    return in;
}
std::ostream& operator << (std::ostream &out, const Fraction &f){
    out << f.m_num << "/" << f.m_den << "\n";
    return out;
}