#include "Student.h"
#include <vector>
#include <windows.h>

class StudentSystem {
private:
    const std::string fileName = "students.dat";

public:
    void addStudent();

    void displayAll();

    void deleteStudent(int roll);

    void updateStudent(int roll);
    void searchByName(std::string query);

    void sortByGPA();
    void generateCSVReport();
    void showProgressBar();
};

