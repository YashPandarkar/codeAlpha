#include <iostream>
#include <iomanip>
#include <string>

// Function to convert grade into grade point
double getGradePoint(std::string grade) {
    if (grade == "O") return 10;
    else if (grade == "A+") return 9;
    else if (grade == "A") return 8;
    else if (grade == "B+") return 7;
    else if (grade == "B") return 6;
    else if (grade == "C") return 5;
    else if (grade == "P") return 4;
    else return 0;   // For F or invalid grade
}

int main() {

    int n;
    std::cout << "Enter number of courses: ";
    std::cin >> n;

    double totalCredits = 0;
    double totalGradePoints = 0;

    for(int i = 1; i <= n; i++) {

        std::string grade;
        int credit;

        std::cout << "\nCourse " << i << std::endl;
        std::cout << "Enter Grade (O, A+, A, B+, B, C, P, F): ";
        std::cin >> grade;

        std::cout << "Enter Credit Hours: ";
        std::cin >> credit;

        double gradePoint = getGradePoint(grade);
        double gradePoints = gradePoint * credit;

        std::cout << "Grade Point: " << gradePoint << std::endl;

        totalCredits += credit;
        totalGradePoints += gradePoints;
    }

    double cgpa = totalGradePoints / totalCredits;

    std::cout << "\nTotal Credits: " << totalCredits << std::endl;
    std::cout << "Total Grade Points: " << totalGradePoints << std::endl;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Final CGPA: " << cgpa << std::endl;

    return 0;
}