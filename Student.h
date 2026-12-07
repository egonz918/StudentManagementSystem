//Elisabeth Gonzalez
//CS 2, FINAL PT2
//PROJECT
//Summary: Student class definition: one student's ID, name and GPA.

#ifndef STUDENT_H
#define STUDENT_H

#include <string>

// std:: written out because a header shouldn't have
// using namespace std; (Chapter 13).
class Student
{
public:
    Student();
    Student(int newId, std::string newName, double newGpa);
    int getId() const;
    std::string getName() const;
    double getGpa() const;
    void display() const;
private:
    int id;
    std::string name;
    double gpa;
};

#endif
