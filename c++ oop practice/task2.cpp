#include <iostream>
#include <string>
using namespace std;

class Student {
private:
    string studentName;
    int rollNo;
    float marks;
    float attendance;

public:
    void displayData() {
        cout << "\n--- Student Information ---" << endl;
        cout << "Name: " << studentName << endl;
        cout << "Roll No: " << rollNo << endl;
        cout << "Marks: " << marks << endl;
        cout << "Attendance: " << attendance << "%" << endl;
    }
    void inputData();
    void calculateResult();
};
void Student::inputData() {
    cout << "Enter Student Name: ";
    getline(cin >> ws, studentName);
    cout << "Enter Roll No: ";
    cin >> rollNo;
    cout << "Enter Marks: ";
    cin >> marks;
    cout << "Enter Attendance Percentage: ";
    cin >> attendance;
}
void Student::calculateResult() {
    if (marks >= 50 && attendance >= 75) {
        cout << "Result: Passed" << endl;
    } else {
        cout << "Result: Failed" << endl;
        if (marks < 50) {
            cout << "Reason: Marks are below 50." << endl;
        }
        if (attendance < 75) {
            cout << "Reason: Attendance is below 75%." << endl;
        }
    }
}

int main() {
    Student s1;
    s1.inputData();
    s1.displayData();
    s1.calculateResult();
    return 0;
}
