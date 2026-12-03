#ifndef STUDENT_H
#define STUDENT_H
#include <iostream>
#include <string>
class Student{
private:
    std::string _firstName;
    std::string _middleName;
    std::string _lastName;
public:
    Student();
    Student(const std::string &fn, const std::string &mn, const std::string &ln);
    Student(const Student &other);
    Student& operator = (const Student &other);
    ~Student();

    std::string getFirstName() const;
    std::string getMiddleName() const;
    std::string getLastName() const;

    void setName(const std::string &text);
    void readText(const std::string &file) const;
    friend std::istream &operator >> (std::istream &in, Student &s);
    friend std::ostream &operator << (std::ostream &out, const Student &s);
};
#endif