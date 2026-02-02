#include "StudentSystem.h"
#include "Student.h"
#include <vector>
#include <string>
#include <algorithm>
#include <windows.h>

    void StudentSystem::addStudent() {
        Student s;
        s.input();
        std::ofstream out(fileName, std::ios::binary | std::ios::app);
        out.write(reinterpret_cast<char*>(&s), sizeof(Student));
        out.close();
        std::cout << "Record saved successfully!\n";
    }

    void StudentSystem::displayAll() {
        Student s;
        std::ifstream in(fileName, std::ios::binary);
        if (!in) { std::cout << "No records found.\n"; return; }

        std::cout << "\n--- Student Records ---\n";
        while (in.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
            s.display();
        }
        in.close();
    }

    void StudentSystem::deleteStudent(int roll) {
        Student s;
        std::ifstream in(fileName, std::ios::binary);
        std::ofstream out("temp.dat", std::ios::binary);
        bool found = false;

        while (in.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
            if (s.rollNumber != roll) {
                out.write(reinterpret_cast<char*>(&s), sizeof(Student));
            }
            else {
                found = true;
            }
        }
        in.close(); out.close();
        remove(fileName.c_str());
        rename("temp.dat", fileName.c_str());

        if (found) std::cout << "Record deleted.\n";
        else std::cout << "Record not found.\n";
    }

    void StudentSystem::updateStudent(int roll) {
        std::fstream file(fileName, std::ios::binary | std::ios::in | std::ios::out);
        Student s;
        bool found = false;

        while (file.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
            if (s.rollNumber == roll) {
                std::cout << "Enter New Details for " << s.name << ":\n";
                s.input(); // Keep the same roll number or update it

                // Move the file pointer back to the start of this record
                int pos = -1 * static_cast<int>(sizeof(Student));
                file.seekp(pos, std::ios::cur);

                file.write(reinterpret_cast<char*>(&s), sizeof(Student));
                found = true;
                break;
            }
        }
        file.close();
        if (!found) std::cout << "Student not found.\n";
    }
    void StudentSystem::searchByName(std::string query) {
        Student s;
        std::ifstream in(fileName, std::ios::binary);
        bool found = false;

        std::cout << "\n--- Search Results ---\n";
        while (in.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
            std::string nameStr = s.name;
            if (nameStr.find(query) != std::string::npos) {
                s.display();
                found = true;
            }
        }
        if (!found) std::cout << "No student found matching: " << query << "\n";
        in.close();
    }

    void StudentSystem::sortByGPA() {
        std::vector<Student> studentList;
        Student s;
        std::ifstream in(fileName, std::ios::binary);

        while (in.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
            studentList.push_back(s);
        }
        in.close();

        if (studentList.empty()) {
            std::cout << "No records to sort.\n";
            return;
        }

        // 2. Sort using a Lambda function (Highest to Lowest)
        std::sort(studentList.begin(), studentList.end(), [](const Student& a, const Student& b) {
            return a.gpa > b.gpa;
            });

        // 3. Display sorted results
        std::cout << "\n--- Students Ranked by GPA ---\n";
        for (const auto& student : studentList) {
            student.display();
        }
    }

    void StudentSystem::generateCSVReport() {
        Student s;
        std::ifstream in(fileName, std::ios::binary);

        if (!in) {
            std::cout << "Error: No data found to export.\n";
            return;
        }

        // Creating the CSV file
        std::ofstream out("Student_Report.csv");
        //titles
        out << "Roll Number,Student Name,GPA,Course\n";

        int count = 0;
        while (in.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
            // We wrap strings in quotes to handle names that might contain commas
            out << s.rollNumber << ","
                << "\"" << s.name << "\","
                << s.gpa << ","
                << "\"" << s.course << "\"\n";
            count++;
        }

        in.close();
        out.close();

        std::cout << "\nSuccess! " << count << " records exported to 'Student_Report.csv'.\n";
        std::cout << "You can now open this file in Excel.\n";
    }

    void StudentSystem::showProgressBar() {
        std::cout << "Generating Report: [";
        for (int i = 0; i < 20; ++i) {
            Sleep(50); // From windows.h
            std::cout << (char)219; // Block character
        }
        std::cout << "] 100%\n";
    }
