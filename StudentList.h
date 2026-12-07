//Elisabeth Gonzalez
//CS 2, FINAL PT2
//PROJECT
//Summary: Defines the StudentList class, a singly linked list of
//         students. Each node is created with new and freed with delete

#ifndef STUDENTLIST_H
#define STUDENTLIST_H

#include "Student.h"

// One link in the list: a student plus a pointer to the next node.
struct Node
{
    Student data;
    Node* next;
};

class StudentList
{
public:
    StudentList();
    StudentList(const StudentList& other);              // copy constructor
    ~StudentList();                                     // destructor
    StudentList& operator=(const StudentList& other);   // assignment
    bool isEmpty() const;
    void addToEnd(const Student& newStudent);
    void insertAt(int position, const Student& newStudent);
    bool find(int searchId, Student& found) const;
    bool remove(int searchId, Student& removed, int& position);
    void display() const;
    void sortByGpa();
private:
    Node* head;
    void copy(const StudentList& other);
    void freeNodes();
};

#endif
