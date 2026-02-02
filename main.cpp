#include <iostream>
#include <string>
#include <windows.h>
#include "StudentSystem.h"

void displayMenu() {
    system("cls");
    // Set color to Cyan for the header
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 11);

    std::cout << "===============================================\n";
    std::cout << "       STUDENT RECORD MANAGEMENT SYSTEM        \n";
    std::cout << "===============================================\n";

    SetConsoleTextAttribute(hConsole, 7); // Reset to White
    std::cout << " 1. Add New Student\n";
    std::cout << " 2. Display All Records\n";
    std::cout << " 3. Search Student by Name\n";
    std::cout << " 4. Update Student Record\n";
    std::cout << " 5. Delete Student Record\n";
    std::cout << " 6. Sort Students by GPA (Rank)\n";
    std::cout << " 7. Export Report (CSV)\n";
    std::cout << " 8. Exit\n";
    std::cout << "-----------------------------------------------\n";
    std::cout << " Enter your choice [1-8]: ";
}

int main() {
    // Set console output to UTF-8 for better character support
    SetConsoleOutputCP(65001);

    StudentSystem sys;
    int choice;
    int tempRoll;
    std::string tempName;

    while (true) {
        displayMenu();

        // Input validation for menu choice
        if (!(std::cin >> choice)) {
            std::cout << "\n Invalid input! Please enter a number.\n";
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            Sleep(1500);
            continue;
        }

        switch (choice) {
        case 1:
            sys.addStudent();
            break;

        case 2:
            sys.displayAll();
            break;

        case 3:
            std::cout << "\n Enter name (or partial name) to search: ";
            std::cin.ignore();
            std::getline(std::cin, tempName);
            sys.searchByName(tempName);
            break;

        case 4:
            std::cout << "\n Enter Roll Number to update: ";
            std::cin >> tempRoll;
            sys.updateStudent(tempRoll);
            break;

        case 5:
            std::cout << "\n Enter Roll Number to delete: ";
            std::cin >> tempRoll;
            sys.deleteStudent(tempRoll);
            break;

        case 6:
            sys.sortByGPA();
            break;

        case 7:
            sys.showProgressBar();
            sys.generateCSVReport();
            break;

        case 8:
            std::cout << "\n Exiting system... Goodbye!\n";
            Sleep(1000);
            return 0;

        default:
            std::cout << "\n Invalid choice! Select between 1 and 8.\n";
            Sleep(1000);
            break;
        }

        std::cout << "\n Press Enter to return to menu...";
        std::cin.ignore(1000, '\n');
        std::cin.get();
    }

    return 0;
}