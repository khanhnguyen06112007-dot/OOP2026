#include "Fraction.h"
#include <cassert>
#include <iostream>
#include <sstream>
#include <stdexcept>

void testConstructorsAndSimplify() {
    Fraction f0;
    assert(f0.getNum() == 0 && f0.getDen() == 1);

    Fraction f1(6, 8);
    assert(f1.getNum() == 3 && f1.getDen() == 4);

    Fraction f2(2, -4);
    assert(f2.getNum() == -1 && f2.getDen() == 2);

    Fraction f3(-6, -9);
    assert(f3.getNum() == 2 && f3.getDen() == 3);

    Fraction f4(0, -5);
    assert(f4.getNum() == 0 && f4.getDen() == 1);

    bool threw = false;
    try {
        Fraction invalid(1, 0);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);

    std::cout << "[PASS] Constructors & simplify\n";
}

void testCopyAndAssign() {
    Fraction a(3, 5);
    Fraction b(a);
    assert(b.getNum() == 3 && b.getDen() == 5);

    Fraction c;
    c = a;
    assert(c.getNum() == 3 && c.getDen() == 5);

    // Self-assignment
    c = c;
    assert(c.getNum() == 3 && c.getDen() == 5);

    std::cout << "[PASS] Copy constructor & operator=\n";
}

void testGettersSettersAndInverse() {
    Fraction f(4, 6); // 2/3
    f.setNum(9);      // 9/3 -> 3/1
    assert(f.getNum() == 3 && f.getDen() == 1);

    f.setDen(-6);     // 3/-6 -> -1/2
    assert(f.getNum() == -1 && f.getDen() == 2);

    bool threwSetDen = false;
    try {
        f.setDen(0);
    } catch (const std::invalid_argument&) {
        threwSetDen = true;
    }
    assert(threwSetDen);

    Fraction inv = f.inverse();
    assert(inv.getNum() == -2 && inv.getDen() == 1);

    Fraction zero(0, 1);
    bool threwInv = false;
    try {
        zero.inverse();
    } catch (const std::invalid_argument&) {
        threwInv = true;
    }
    assert(threwInv);

    std::cout << "[PASS] Getters, setters & inverse\n";
}

void testArithmetic() {
    Fraction a(1, 2);
    Fraction b(1, 3);
    Fraction c(-2, 3);

    Fraction sum = a + b;
    assert(sum.getNum() == 5 && sum.getDen() == 6);

    Fraction diff = a - b;
    assert(diff.getNum() == 1 && diff.getDen() == 6);

    Fraction prod = a * c;
    assert(prod.getNum() == -1 && prod.getDen() == 3);

    Fraction quot = a / b;
    assert(quot.getNum() == 3 && quot.getDen() == 2);

    Fraction zero(0, 1);
    bool threwDiv = false;
    try {
        Fraction bad = a / zero;
        (void)bad;
    } catch (const std::invalid_argument&) {
        threwDiv = true;
    }
    assert(threwDiv);

    std::cout << "[PASS] Arithmetic operators (+, -, *, /)\n";
}

void testComparisons() {
    Fraction a(1, 2);
    Fraction b(2, 4);
    Fraction c(2, 3);
    Fraction neg(-1, 2);

    assert(a == b);
    assert(!(a != b));
    assert(a != c);
    assert(a < c);
    assert(c > a);
    assert(neg < a);
    assert(a <= b);
    assert(a <= c);
    assert(a >= b);
    assert(c >= a);

    std::cout << "[PASS] Comparison operators (==, !=, <, >, <=, >=)\n";
}

void testStreamOperators() {
    // Test operator<<
    Fraction f(6, -8);
    std::ostringstream oss;
    oss << f;
    assert(oss.str() == "-3/4\n");

    // Test operator>> with valid input
    Fraction in1;
    std::istringstream iss1(" -6 8 ");
    iss1 >> in1;
    assert(in1.getNum() == -3 && in1.getDen() == 4);

    // Test operator>> with invalid characters and 0 denominator before valid numbers
    Fraction in2;
    std::istringstream iss2("abc 4 0 -6");
    iss2 >> in2;
    assert(in2.getNum() == -2 && in2.getDen() == 3);

    std::cout << "[PASS] Stream operators (<<, >>)\n";
}

int main() {
    testConstructorsAndSimplify();
    testCopyAndAssign();
    testGettersSettersAndInverse();
    testArithmetic();
    testComparisons();
    testStreamOperators();

    std::cout << "\nAll Fraction tests passed!\n";
    return 0;
}
