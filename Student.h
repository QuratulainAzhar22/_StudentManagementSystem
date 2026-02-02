#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <fstream>
#include <cstring>

class Student {
public:
    int rollNumber;
    char name[50];
    float gpa;
    char course[30];

    Student() : rollNumber(0), gpa(0.0) {}

    void input();
    void display() const;
};

#endif
