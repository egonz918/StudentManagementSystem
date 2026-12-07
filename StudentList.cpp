//Elisabeth Gonzalez
//CS 2, FINAL PT2
//PROJECT
//Summary: Member function definitions for the StudentList class
//         (a singly linked list of students).

#include <iostream>
#include "StudentList.h"
using namespace std;

// Function: StudentList  In: none  Out: none
// Description: Starts an empty list.
StudentList::StudentList()
{
    head = nullptr;
}

// Function: StudentList (copy constructor)  In: another list  Out: none
// Description: Deep copy: builds new nodes instead of sharing pointers.
StudentList::StudentList(const StudentList& other)
{
    head = nullptr;
    copy(other);
}

// Function: ~StudentList  In: none  Out: none
// Description: Destructor; deletes every node so no memory leaks.
StudentList::~StudentList()
{
    freeNodes();
}

// Function: operator=  In: another list  Out: this list
// Description: Frees this list's nodes, then deep-copies the other list.
StudentList& StudentList::operator=(const StudentList& other)
{
    if (this != &other)
    {
        freeNodes();
        copy(other);
    }
    return *this;
}

// Function: copy  In: another list  Out: none
// Description: Appends a copy of each of the other list's students.
void StudentList::copy(const StudentList& other)
{
    for (Node* current = other.head; current != nullptr;
        current = current->next)
    {
        addToEnd(current->data);
    }
}

// Function: freeNodes  In: none  Out: none
// Description: Deletes every node, saving next before each delete.
void StudentList::freeNodes()
{
    Node* toDelete = head;
    while (toDelete != nullptr)
    {
        Node* nextToDelete = toDelete->next;
        delete toDelete;
        toDelete = nextToDelete;
    }
    head = nullptr;
}

// Function: isEmpty  In: none  Out: true if the list has no students
// Description: The list is empty when head points nowhere.
bool StudentList::isEmpty() const
{
    return head == nullptr;
}

// Function: addToEnd  In: a student  Out: none
// Description: Makes a new node and links it after the last node.
void StudentList::addToEnd(const Student& newStudent)
{
    Node* newNode = new Node;
    newNode->data = newStudent;
    newNode->next = nullptr;

    if (head == nullptr)
    {
        head = newNode;
    }
    else
    {
        Node* last = head;
        while (last->next != nullptr)
        {
            last = last->next;
        }
        last->next = newNode;
    }
}

// Function: insertAt  In: position (0 = front), a student  Out: none
// Description: Links a new node in at that position (used by undo to
//   put a deleted student back where it was). Past the end = append.
void StudentList::insertAt(int position, const Student& newStudent)
{
    Node* newNode = new Node;
    newNode->data = newStudent;

    if (position <= 0 || head == nullptr)
    {
        newNode->next = head;
        head = newNode;
    }
    else
    {
        Node* before = head;
        int count = 1;
        while (count < position && before->next != nullptr)
        {
            before = before->next;
            count++;
        }
        newNode->next = before->next;
        before->next = newNode;
    }
}

// Function: find  In: an ID; Out: true if found, and the student by ref
// Description: Linear search from the head (a linked list has no
//   random access, so binary search can't be used).
bool StudentList::find(int searchId, Student& found) const
{
    for (Node* current = head; current != nullptr; current = current->next)
    {
        if (current->data.getId() == searchId)
        {
            found = current->data;
            return true;
        }
    }
    return false;
}

// Function: remove  In: an ID  Out: true if removed; the removed student
//   and its position (0 = front) by reference
// Description: Unlinks the node with that ID and deletes it. Tracks the
//   previous node so it can relink around the one being removed.
bool StudentList::remove(int searchId, Student& removed, int& position)
{
    Node* previous = nullptr;
    Node* current = head;
    position = 0;

    while (current != nullptr && current->data.getId() != searchId)
    {
        previous = current;
        current = current->next;
        position++;
    }

    if (current == nullptr)
    {
        return false;
    }

    if (previous == nullptr)
    {
        head = current->next;
    }
    else
    {
        previous->next = current->next;
    }
    removed = current->data;
    delete current;
    return true;
}

// Function: display  In: none  Out: one line per student
// Description: Walks the list from head to the end.
void StudentList::display() const
{
    for (Node* current = head; current != nullptr; current = current->next)
    {
        current->data.display();
    }
}

// Function: sortByGpa  In: none  Out: none
// Description: Bubble sort, highest GPA first. Swaps the students stored
//   in neighboring nodes; stops after a pass with no swaps. Equal GPAs
//   are never swapped, so they keep their order.
void StudentList::sortByGpa()
{
    bool swapped;
    do
    {
        swapped = false;
        for (Node* current = head;
            current != nullptr && current->next != nullptr;
            current = current->next)
        {
            if (current->data.getGpa() < current->next->data.getGpa())
            {
                Student temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
                swapped = true;
            }
        }
    } while (swapped);
}
