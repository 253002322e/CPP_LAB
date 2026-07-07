#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

class Student {
private:
    int id;
    string name;
    string department;
    int semester;
    double marks[5];

public:
    void inputData() {
        cout << "Enter Student ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Department: ";
        getline(cin, department);
        cout << "Enter Semester: ";
        cin >> semester;
        cout << "Enter marks of 5 courses: ";
        for (int i = 0; i < 5; i++) {
            cin >> marks[i];
        }
    }

    double calculateTotal() {
        double total = 0;
        for (int i = 0; i < 5; i++) {
            total += marks[i];
        }
        return total;
    }

    double calculateAverage() {
        return calculateTotal() / 5;
    }

    double calculateGPA() {
        double avg = calculateAverage();
        if (avg >= 80) return 4.00;
        else if (avg >= 75) return 3.75;
        else if (avg >= 70) return 3.50;
        else if (avg >= 65) return 3.25;
        else if (avg >= 60) return 3.00;
        else if (avg >= 55) return 2.75;
        else if (avg >= 50) return 2.50;
        else if (avg >= 45) return 2.25;
        else if (avg >= 40) return 2.00;
        else return 0.00;
    }

    string getLetterGrade() {
        double avg = calculateAverage();
        if (avg >= 80) return "A+";
        else if (avg >= 75) return "A";
        else if (avg >= 70) return "A-";
        else if (avg >= 65) return "B+";
        else if (avg >= 60) return "B";
        else if (avg >= 55) return "B-";
        else if (avg >= 50) return "C+";
        else if (avg >= 45) return "C";
        else if (avg >= 40) return "D";
        else return "F";
    }

    void displayMarksheet() {
        cout << "\n========================================\n";
        cout << "           STUDENT MARKSHEET\n";
        cout << "========================================\n";
        cout << "Student ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Department: " << department << endl;
        cout << "Semester: " << semester << endl;
        cout << "Marks: ";
        for (int i = 0; i < 5; i++) {
            cout << marks[i] << " ";
        }
        cout << endl;
        cout << "Total: " << calculateTotal() << endl;
        cout << "Average: " << fixed << setprecision(2) << calculateAverage() << endl;
        cout << "GPA: " << fixed << setprecision(2) << calculateGPA() << endl;
        cout << "Letter Grade: " << getLetterGrade() << endl;
        cout << "========================================\n";
    }

    int getID() { return id; }
    string getDepartment() { return department; }
    double getGPA() { return calculateGPA(); }
};

void searchStudent(Student students[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (students[i].getID() == id) {
            students[i].displayMarksheet();
            return;
        }
    }
    cout << "Student not found!" << endl;
}

void sortByGPA(Student students[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (students[j].getGPA() < students[j + 1].getGPA()) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

void displayTopper(Student students[], int count) {
    if (count == 0) return;
    int topIndex = 0;
    for (int i = 1; i < count; i++) {
        if (students[i].getGPA() > students[topIndex].getGPA()) {
            topIndex = i;
        }
    }
    cout << "\n============== TOPPER ==============\n";
    students[topIndex].displayMarksheet();
}

void departmentWiseAverageGPA(Student students[], int count) {
    string depts[100];
    double sum[100] = {0};
    int deptCount[100] = {0};
    int uniqueDepts = 0;

    for (int i = 0; i < count; i++) {
        string dept = students[i].getDepartment();
        bool found = false;
        for (int j = 0; j < uniqueDepts; j++) {
            if (depts[j] == dept) {
                sum[j] += students[i].getGPA();
                deptCount[j]++;
                found = true;
                break;
            }
        }
        if (!found) {
            depts[uniqueDepts] = dept;
            sum[uniqueDepts] = students[i].getGPA();
            deptCount[uniqueDepts] = 1;
            uniqueDepts++;
        }
    }

    cout << "\nDepartment-wise Average GPA:\n";
    for (int i = 0; i < uniqueDepts; i++) {
        cout << depts[i] << ": " << fixed << setprecision(2)
             << sum[i] / deptCount[i] << endl;
    }
}

int main() {
    const int MAX_STUDENTS = 20;
    Student students[MAX_STUDENTS];
    int count = 0;
    int choice;

    do {
        cout << "\n===== STUDENT RECORD MANAGEMENT =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search by ID\n";
        cout << "4. Sort by GPA (Descending)\n";
        cout << "5. Display Topper\n";
        cout << "6. Department-wise Average GPA\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                if (count < MAX_STUDENTS) {
                    students[count].inputData();
                    count++;
                } else {
                    cout << "Maximum students reached!\n";
                }
                break;
            case 2:
                for (int i = 0; i < count; i++) {
                    students[i].displayMarksheet();
                }
                break;
            case 3:
                int id;
                cout << "Enter Student ID: ";
                cin >> id;
                searchStudent(students, count, id);
                break;
            case 4:
                sortByGPA(students, count);
                cout << "Sorted by GPA (Descending)\n";
                for (int i = 0; i < count; i++) {
                    students[i].displayMarksheet();
                }
                break;
            case 5:
                displayTopper(students, count);
                break;
            case 6:
                departmentWiseAverageGPA(students, count);
                break;
            case 7:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 7);

    return 0;
}