//Elisabeth Gonzalez
//CS 2, FINAL PT2
//PROJECT
//Summary: Member function definitions for the Student class.

#include <iostream>
#include <iomanip>
#include "Student.h"
using namespace std;

// Function: Student  In: none  Out: none
// Description: Default constructor; blank student (needed by Node).
Student::Student()
{
    id = 0;
    name = "";
    gpa = 0.0;
}

// Function: Student  In: ID, name, GPA  Out: none
// Description: Builds a student from the three values.
Student::Student(int newId, string newName, double newGpa)
{
    id = newId;
    name = newName;
    gpa = newGpa;
}

// Function: getId / getName / getGpa  In: none  Out: one data member
// Description: Accessors; they read the data without changing it.
int Student::getId() const
{
    return id;
}

string Student::getName() const
{
    return name;
}

double Student::getGpa() const
{
    return gpa;
}

// Function: display  In: none  Out: one line on screen
// Description: Prints one student. Shows 1 decimal for GPAs like 3.7
//   or 2.0, and 2 for GPAs like 3.25.
void Student::display() const
{
    int hundredths = static_cast<int>(gpa * 100 + 0.5);

    cout << "ID: " << id << "  Name: " << name << "  GPA: " << fixed;
    if (hundredths % 10 == 0)
    {
        cout << setprecision(1) << gpa << endl;
    }
    else
    {
        cout << setprecision(2) << gpa << endl;
    }
}
