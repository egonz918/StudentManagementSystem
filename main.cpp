//Elisabeth Gonzalez
//CS 2, FINAL PT2
//PROJECT
//Summary: A menu style, Student Management System. User can add,
//         display, search, delete and sort students (ID, name,GPA),
//         make a student queue, and undo the last action.

/*
********** PROGRAM STRUCTURE **********
- Student (Student.h / Student.cpp): a class holding one student's ID,
  name and GPA. The data is private and read through accessors.
- StudentList (StudentList.h / StudentList.cpp): a singly linked list of
  Nodes built with new and freed with delete. The linked list allows
  students to be added or removed by changing pointers instead of moving
  other students around in memory. Since the list uses dynamic memory,
  it includes the Big Three: a copy constructor, assignment operator,
  and destructor. These are used when making a copy of the list so sorting
  can be undone.
- Undo stack (stack<Action>): every add, delete, sort, queue add and
  queue process is pushed as an Action. Undo pops the most recent one
  (last in, first out) and reverses it.
- Waiting queue (queue<Student>): students line up to be served.
  Processing removes the student who was there first.
     Queue = FIFO (first in, first out); stack = LIFO (last in, first out
***************************************

********** GUIDE **********
Show menu once.
Repeat until the user chooses 0:
    Read a menu choice, re-prompting until it is a number.
    Add: read and check the ID, name and GPA; reject a duplicate ID;
        add the student to the end of the list; remember the add.
    Display: show every student, or say the list is empty.
    Search: read an ID and show that student, or say it was not found.
    Delete: read an ID, remove that student, remember the delete.
    Sort: save a copy of the list, then reorder it from highest GPA
        to lowest; remember the sort.
    Add to queue: read an ID, put a copy of that student at the back
        of the queue, remember it.
    Process queue: serve and remove the student at the front of the
        queue, remember who it was.
    Undo: reverse the most recent action.
    Anything else: say the choice is invalid.
Say goodbye and free the list's memory.
***************************
*/

#include <iostream>
#include <string>
#include <stack>
#include <queue>
#include "Student.h"
#include "StudentList.h"
using namespace std;

// One undoable action, saved on the undo stack.
struct Action
{
    char type;            // 'A' added, 'D' deleted, 'S' sorted,
    // 'Q' added to queue, 'P' processed from queue
    Student student;      // the student involved (A, D, Q, P)
    int position;         // where a deleted student was in the list (D)
    StudentList before;   // the list's order before sorting (S)
};

void showMenu();
int readInt(const string& prompt);
double readDouble(const string& prompt);
void addStudent(StudentList& list, stack<Action>& undoStack);
void displayStudents(const StudentList& list);
void searchStudent(const StudentList& list);
void deleteStudent(StudentList& list, stack<Action>& undoStack);
void sortStudents(StudentList& list, stack<Action>& undoStack);
void addToQueue(const StudentList& list, queue<Student>& waitQueue,
    stack<Action>& undoStack);
void processQueue(queue<Student>& waitQueue, stack<Action>& undoStack);
void removeLastInQueue(queue<Student>& waitQueue);
void returnToFrontOfQueue(queue<Student>& waitQueue,
    const Student& student);
void undoLastAction(StudentList& list, queue<Student>& waitQueue,
    stack<Action>& undoStack);

int main()
{
    StudentList list;
    stack<Action> undoStack;
    queue<Student> waitQueue;
    int choice;

    showMenu();
    do
    {
        choice = readInt("Enter your choice: ");
        switch (choice)
        {
        case 1:
            addStudent(list, undoStack);
            break;
        case 2:
            displayStudents(list);
            break;
        case 3:
            searchStudent(list);
            break;
        case 4:
            deleteStudent(list, undoStack);
            break;
        case 5:
            sortStudents(list, undoStack);
            break;
        case 6:
            addToQueue(list, waitQueue, undoStack);
            break;
        case 7:
            processQueue(waitQueue, undoStack);
            break;
        case 8:
            undoLastAction(list, waitQueue, undoStack);
            break;
        case 0:
            cout << endl << "Goodbye!" << endl;
            break;
        default:
            cout << endl << "Invalid choice. Please enter a number from "
                << "0 to 8." << endl << endl;
        }
    } while (choice != 0);

    return 0;
}

// Function: showMenu  In: none  Out: the menu on the screen
// Description: Prints the title and the nine menu options.
void showMenu()
{
    cout << "=================================" << endl;
    cout << "      STUDENT MANAGEMENT SYSTEM" << endl;
    cout << "=================================" << endl;
    cout << "1. Add Student" << endl;
    cout << "2. Display Students" << endl;
    cout << "3. Search Student" << endl;
    cout << "4. Delete Student" << endl;
    cout << "5. Sort Students by GPA" << endl;
    cout << "6. Add Student to Queue" << endl;
    cout << "7. Process Queue" << endl;
    cout << "8. Undo Last Action" << endl;
    cout << "0. Exit" << endl;
    cout << endl;
}

// Function: readInt  In: a prompt  Out: a whole number the user typed
// Description: Re-prompts until cin reads an int (clear / ignore
//   recovery), then discards the rest of the line.
int readInt(const string& prompt)
{
    int value;
    cout << prompt;
    while (!(cin >> value))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Please enter a whole number." << endl;
        cout << prompt;
    }
    cin.ignore(1000, '\n');
    return value;
}

// Function: readDouble  In: a prompt  Out: a number the user typed
// Description: Same recovery as readInt, for decimal numbers.
double readDouble(const string& prompt)
{
    double value;
    cout << prompt;
    while (!(cin >> value))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Please enter a number." << endl;
        cout << prompt;
    }
    cin.ignore(1000, '\n');
    return value;
}

// Function: addStudent  In: the list, the undo stack  Out: none
// Description: Reads a positive, unused ID, a non-blank name and a GPA
//   from 0.0 to 4.0; adds the student and pushes an 'A' undo record.
void addStudent(StudentList& list, stack<Action>& undoStack)
{
    Student existing;
    string name;

    cout << endl;
    int id = readInt("Enter ID: ");
    while (id <= 0)
    {
        cout << "ID must be a positive whole number." << endl;
        id = readInt("Enter ID: ");
    }
    if (list.find(id, existing))
    {
        cout << endl << "A student with ID " << id << " already exists ("
            << existing.getName() << ")." << endl << endl;
        return;
    }

    cout << "Enter name: ";
    getline(cin, name);
    while (name == "")
    {
        cout << "Name cannot be blank." << endl;
        cout << "Enter name: ";
        getline(cin, name);
    }

    double gpa = readDouble("Enter GPA: ");
    while (gpa < 0.0 || gpa > 4.0)
    {
        cout << "GPA must be from 0.0 to 4.0." << endl;
        gpa = readDouble("Enter GPA: ");
    }

    Student newStudent(id, name, gpa);
    list.addToEnd(newStudent);

    Action added;
    added.type = 'A';
    added.student = newStudent;
    added.position = -1;
    undoStack.push(added);

    cout << endl << "Student added successfully." << endl << endl;
}

// Function: displayStudents  In: the list  Out: the student list
// Description: Prints every student, or a message if there are none.
void displayStudents(const StudentList& list)
{
    cout << endl;
    if (list.isEmpty())
    {
        cout << "No students to display." << endl << endl;
        return;
    }
    cout << "Student List" << endl;
    cout << "------------" << endl;
    list.display();
    cout << endl;
}

// Function: searchStudent  In: the list  Out: the student, or a message
// Description: Reads an ID and searches the list for it.
void searchStudent(const StudentList& list)
{
    Student found;

    cout << endl;
    if (list.isEmpty())
    {
        cout << "No students in the list to search." << endl << endl;
        return;
    }
    int id = readInt("Enter student ID: ");
    cout << endl;
    if (list.find(id, found))
    {
        cout << "Student found:" << endl;
        found.display();
    }
    else
    {
        cout << "No student with ID " << id << " was found." << endl;
    }
    cout << endl;
}

// Function: deleteStudent  In: the list, the undo stack  Out: none
// Description: Reads an ID, removes that student, and pushes a 'D' undo
//   record holding the student and the position it was removed from.
void deleteStudent(StudentList& list, stack<Action>& undoStack)
{
    Action deleted;

    cout << endl;
    if (list.isEmpty())
    {
        cout << "No students in the list to delete." << endl << endl;
        return;
    }
    int id = readInt("Enter student ID: ");
    if (list.remove(id, deleted.student, deleted.position))
    {
        deleted.type = 'D';
        undoStack.push(deleted);
        cout << deleted.student.getName() << " (ID " << id << ") deleted."
            << endl;
    }
    else
    {
        cout << "No student with ID " << id << " was found." << endl;
    }
    cout << endl;
}

// Function: sortStudents  In: the list, the undo stack  Out: none
// Description: Saves a copy of the list (assignment operator, a deep
//   copy) in an 'S' undo record, then sorts by GPA, highest first.
void sortStudents(StudentList& list, stack<Action>& undoStack)
{
    cout << endl;
    if (list.isEmpty())
    {
        cout << "No students to sort." << endl << endl;
        return;
    }

    Action sorted;
    sorted.type = 'S';
    sorted.position = -1;
    sorted.before = list;
    undoStack.push(sorted);

    list.sortByGpa();
    cout << "Students sorted by GPA." << endl << endl;
}

// Function: addToQueue  In: the list, the queue, the undo stack
//   Out: none
// Description: Reads an ID, pushes a copy of that student onto the back
//   of the queue, and pushes a 'Q' undo record.
void addToQueue(const StudentList& list, queue<Student>& waitQueue,
    stack<Action>& undoStack)
{
    Student found;

    cout << endl;
    if (list.isEmpty())
    {
        cout << "No students in the list to add to the queue." << endl
            << endl;
        return;
    }
    int id = readInt("Enter student ID: ");
    if (list.find(id, found))
    {
        waitQueue.push(found);

        Action queued;
        queued.type = 'Q';
        queued.student = found;
        queued.position = -1;
        undoStack.push(queued);

        cout << found.getName() << " added to queue." << endl;
    }
    else
    {
        cout << "No student with ID " << id << " was found." << endl;
    }
    cout << endl;
}

// Function: processQueue  In: the queue, the undo stack  Out: none
// Description: Serves the student at the front of the queue (FIFO):
//   front() reads it, pop() removes it, and a 'P' undo record keeps it.
void processQueue(queue<Student>& waitQueue, stack<Action>& undoStack)
{
    cout << endl;
    if (waitQueue.size() == 0)
    {
        cout << "The queue is empty." << endl << endl;
        return;
    }

    Action processed;
    processed.type = 'P';
    processed.student = waitQueue.front();
    processed.position = -1;
    undoStack.push(processed);

    cout << "Processing: " << waitQueue.front().getName() << endl << endl;
    waitQueue.pop();
}

// Function: removeLastInQueue  In: the queue  Out: none
// Description: A queue can only remove from the front, so move every
//   student except the last one from the front to the back. The last
//   one is then at the front, and pop() removes it. The others end up
//   in the original order.
void removeLastInQueue(queue<Student>& waitQueue)
{
    int count = waitQueue.size();
    for (int i = 0; i < count - 1; i++)
    {
        waitQueue.push(waitQueue.front());
        waitQueue.pop();
    }
    waitQueue.pop();
}

// Function: returnToFrontOfQueue  In: the queue, a student  Out: none
// Description: A queue can only add at the back, so push the student
//   there, then move every student ahead of it from the front to the
//   back. The student is then at the front, and the rest keep their
//   order.
void returnToFrontOfQueue(queue<Student>& waitQueue,
    const Student& student)
{
    waitQueue.push(student);
    int count = waitQueue.size();
    for (int i = 0; i < count - 1; i++)
    {
        waitQueue.push(waitQueue.front());
        waitQueue.pop();
    }
}

// Function: undoLastAction  In: the list, the queue, the undo stack
//   Out: none
// Description: Pops the most recent action (LIFO) & reverses it.
void undoLastAction(StudentList& list, queue<Student>& waitQueue,
    stack<Action>& undoStack)
{
    cout << endl;
    if (undoStack.size() == 0)
    {
        cout << "Nothing to undo." << endl << endl;
        return;
    }

    Action last = undoStack.top();
    undoStack.pop();
    string who = last.student.getName() + " (ID "
        + to_string(last.student.getId()) + ")";

    if (last.type == 'A')
    {
        Student removed;
        int position;
        list.remove(last.student.getId(), removed, position);
        cout << "Undo: added student " << who << " removed." << endl;
    }
    else if (last.type == 'D')
    {
        list.insertAt(last.position, last.student);
        cout << "Undo: deleted student " << who << " restored." << endl;
    }
    else if (last.type == 'S')
    {
        list = last.before;
        cout << "Undo: sort reversed; the previous order is restored."
            << endl;
    }
    else if (last.type == 'Q')
    {
        removeLastInQueue(waitQueue);
        cout << "Undo: " << who << " removed from the queue." << endl;
    }
    else
    {
        returnToFrontOfQueue(waitQueue, last.student);
        cout << "Undo: " << who << " returned to the front of the queue."
            << endl;
    }
    cout << endl;
}