#include "Student.h"
#include <cassert>
#include <iostream>
#include <sstream>

void testConstructorsAndAssign() {
    Student s0;
    assert(s0.getFirstName().empty() && s0.getMiddleName().empty() && s0.getLastName().empty());

    Student s1("Nguyen", "Van", "Khanh");
    assert(s1.getFirstName() == "Nguyen");
    assert(s1.getMiddleName() == "Van");
    assert(s1.getLastName() == "Khanh");

    Student s2(s1);
    assert(s2.getFirstName() == "Nguyen" && s2.getMiddleName() == "Van" && s2.getLastName() == "Khanh");

    Student s3;
    s3 = s1;
    assert(s3.getFirstName() == "Nguyen" && s3.getMiddleName() == "Van" && s3.getLastName() == "Khanh");

    // Self-assignment
    s3 = s3;
    assert(s3.getFirstName() == "Nguyen" && s3.getMiddleName() == "Van" && s3.getLastName() == "Khanh");

    std::cout << "[PASS] Constructors, copy & operator=\n";
}

void testSetName() {
    Student s;

    // 4 words with extra spaces
    s.setName("   Nguyen   Le     Truong  Tin   ");
    assert(s.getFirstName() == "Nguyen");
    assert(s.getMiddleName() == "Le Truong");
    assert(s.getLastName() == "Tin");

    // 3 words
    s.setName("Nguyen   Van   Khanh");
    assert(s.getFirstName() == "Nguyen");
    assert(s.getMiddleName() == "Van");
    assert(s.getLastName() == "Khanh");

    // 2 words (no middle name)
    s.setName("Nguyen   Khanh");
    assert(s.getFirstName() == "Nguyen");
    assert(s.getMiddleName() == "");
    assert(s.getLastName() == "Khanh");

    // 1 word
    s.setName("   Khanh   ");
    assert(s.getFirstName() == "");
    assert(s.getMiddleName() == "");
    assert(s.getLastName() == "Khanh");

    // Empty / whitespace only
    s.setName("    ");
    assert(s.getFirstName() == "" && s.getMiddleName() == "" && s.getLastName() == "");

    std::cout << "[PASS] setName (1, 2, 3, 4 words & empty)\n";
}

void testStreamOperators() {
    Student s1("Nguyen", "Van", "Khanh");
    Student s2("Nguyen", "", "Khanh");
    Student s3("", "", "Khanh");

    std::ostringstream oss;
    oss << s1 << s2 << s3;
    assert(oss.str() ==
           "Full name: Nguyen Van Khanh\n"
           "Full name: Nguyen Khanh\n"
           "Full name: Khanh\n");

    std::istringstream iss("Tran\nThi Thu\nYen\n");
    Student s4;
    iss >> s4;
    assert(s4.getFirstName() == "Tran");
    assert(s4.getMiddleName() == "Thi Thu");
    assert(s4.getLastName() == "Yen");

    std::cout << "[PASS] Stream operators (<<, >>)\n";
}

void testReadText() {
    std::cout << "--- Reading name.txt ---\n";
    Student reader;
    reader.readText("name.txt");

    std::cout << "--- Reading missing file (should handle gracefully) ---\n";
    reader.readText("khong_ton_tai.txt");

    std::cout << "[PASS] readText\n";
}

int main() {
    testConstructorsAndAssign();
    testSetName();
    testStreamOperators();
    testReadText();

    std::cout << "\nAll Student tests passed!\n";
    return 0;
}
