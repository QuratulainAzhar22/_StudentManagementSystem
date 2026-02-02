#include "Student.h"
void Student::input() {
    std::cout << "Enter Roll Number: "; std::cin >> rollNumber;
    std::cin.ignore(); // Clear buffer
    std::cout << "Enter Name: "; std::cin.getline(name, 50);
    std::cout << "Enter GPA: "; std::cin >> gpa;
    std::cin.ignore();
    std::cout << "Enter Course: "; std::cin.getline(course, 30);
}

void Student::display() const {
    std::cout << "Roll: " << rollNumber << " | Name: " << name
        << " | GPA: " << gpa << " | Course: " << course << "\n";
}