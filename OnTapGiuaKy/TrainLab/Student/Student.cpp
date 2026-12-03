#include "Student.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

Student::Student() : _firstName(""), _middleName(""), _lastName("") {}

Student::Student(const std::string &fn, const std::string &mn, const std::string &ln)
    : _firstName(fn), _middleName(mn), _lastName(ln) {}

Student::Student(const Student &other)
    : _firstName(other._firstName), _middleName(other._middleName), _lastName(other._lastName) {}

Student& Student::operator = (const Student &other){
    if (this != &other){
        this->_firstName = other._firstName;
        this->_middleName = other._middleName;
        this->_lastName = other._lastName;
    }
    return *this;
}

Student::~Student(){}

std::string Student::getFirstName() const {
    return _firstName;
}

std::string Student::getMiddleName() const {
    return _middleName;
}

std::string Student::getLastName() const {
    return _lastName;
}

void Student::setName(const std::string &text){
    std::vector<std::string> temp;
    std::stringstream ss(text);
    std::string res;
    while (ss >> res){
        temp.push_back(res);
    }

    int n = static_cast<int>(temp.size());
    this->_firstName = "";
    this->_middleName = "";
    this->_lastName = "";

    if (n == 0){
        return;
    }
    if (n == 1){
        this->_lastName = temp[0];
        return;
    }

    this->_firstName = temp[0];
    for (int i = 1; i < n - 1; i++){
        if (i > 1){
            this->_middleName += " ";
        }
        this->_middleName += temp[i];
    }
    this->_lastName = temp[n - 1];
}

std::istream &operator >> (std::istream &in, Student &s){
    std::getline(in, s._firstName);
    std::getline(in, s._middleName);
    std::getline(in, s._lastName);
    return in;
}

std::ostream &operator << (std::ostream &out, const Student &s){
    std::string fullName;
    if (!s._firstName.empty()){
        fullName += s._firstName;
    }
    if (!s._middleName.empty()){
        if (!fullName.empty()) fullName += " ";
        fullName += s._middleName;
    }
    if (!s._lastName.empty()){
        if (!fullName.empty()) fullName += " ";
        fullName += s._lastName;
    }
    out << "Full name: " << fullName << "\n";
    return out;
}

void Student::readText(const std::string &file) const{
    std::ifstream fin(file);
    if (!fin.is_open()){
        std::cerr << "Khong the mo file: " << file << "\n";
        return;
    }
    std::string line;
    while (std::getline(fin, line)){
        Student a;
        a.setName(line);
        if (a._firstName.empty() && a._middleName.empty() && a._lastName.empty()){
            continue;
        }
        std::cout << a;
    }
}
