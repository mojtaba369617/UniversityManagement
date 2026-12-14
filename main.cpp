
#include <iostream>
#include <string>
#include <limits>

#include "include/UniversitySystem.h"

using namespace std;

// Display student status
string statusToString(Status status)
{
    switch (status)
    {
    case Registered:
        return "Registered";

    case Confirmed:
        return "Confirmed";

    case Rejected:
        return "Rejected";
    }

    return "Unknown";
}

// Register a new student
void registerNewStudent(UniversitySystem& university)
{
    string nationalCode, firstName, lastName, phone;
    char genderInput;
    int rank, majorCode;

    cout << "National Code: ";
    cin >> nationalCode;

    cout << "First Name: ";
    cin >> firstName;

    cout << "Last Name: ";
    cin >> lastName;

    cout << "Gender (M/F): ";
    cin >> genderInput;

    cout << "Phone Number: ";
    cin >> phone;

    cout << "Entrance Rank: ";
    cin >> rank;

    cout << "Major Code (11/12/13): ";
    cin >> majorCode;

    Gender gender;

    if (genderInput == 'M' || genderInput == 'm')
        gender = Male;
    else if (genderInput == 'F' || genderInput == 'f')
        gender = Female;
    else
        throw UniversityError("Invalid gender. Use M or F.");

    Student student(
        nationalCode,
        firstName,
        lastName,
        gender,
        phone,
        rank,
        majorCode
    );

    university.registerStudent(student);

    cout << "Student registered successfully!\n";
}

// Confirm or reject a student
void manageStudent(UniversitySystem& university)
{
    string code;
    char action;

    cout << "National Code: ";
    cin >> code;

    cout << "Confirm or Reject? (C/R): ";
    cin >> action;

    if (action == 'C' || action == 'c')
    {
        university.confirmStudent(code);
        cout << "Student confirmed successfully!\n";
    }
    else if (action == 'R' || action == 'r')
    {
        university.rejectStudent(code);
        cout << "Student rejected successfully!\n";
    }
    else
    {
        throw UniversityError("Invalid operation.");
    }
}

// Search and list students
void searchAndList(UniversitySystem& university)
{
    int choice;

    cout << "\n1. Search Student\n";
    cout << "2. List All Students\n";
    cout << "Choice: ";
    cin >> choice;

    if (choice == 1)
    {
        string code;

        cout << "National Code: ";
        cin >> code;

        int index = university.findStudent(code);

        if (index == -1)
        {
            cout << "Student not found.\n";
            return;
        }

        Student student = university.getStudent(index);

        cout << student;
        cout << "Status: "
             << statusToString(student.getStatus()) << '\n';
    }
    else if (choice == 2)
    {
        for (int i = 0; i < university.getStudentCount(); i++)
        {
            Student student = university.getStudent(i);

            cout << "\n--------------------\n";
            cout << student;
            cout << "Status: "
                 << statusToString(student.getStatus()) << '\n';
        }
    }
    else
    {
        cout << "Invalid choice.\n";
    }
}

// Build and display sections
void showSections(UniversitySystem& university)
{
    int majorCode;

    cout << "Major Code (11/12/13): ";
    cin >> majorCode;

    Section sections[5];

    int count = university.buildSections(
        majorCode,
        sections,
        5
    );

    if (count == 0)
    {
        cout << "No confirmed students in this major.\n";
        return;
    }

    for (int i = 0; i < count; i++)
    {
        cout << "\nSection: "
             << sections[i].getSectionId() << '\n';

        for (int j = 0;
             j < sections[i].getStudentCount();
             j++)
        {
            cout << sections[i].getStudent(j);
            cout << "--------------------\n";
        }
    }
}

// Display major statistics
void majorReport(UniversitySystem& university)
{
    for (int i = 0; i < 3; i++)
    {
        Major major = university.getMajor(i);

        cout << "\nMajor: "
             << major.getMajorName() << '\n';

        cout << "Major Code: "
             << major.getMajorCode() << '\n';

        cout << "Capacity: "
             << major.getCapacity() << '\n';

        cout << "Confirmed Students: "
             << university.getConfirmedCount(
                    major.getMajorCode()
                ) << '\n';

        cout << "Average Rank: "
             << university.getAverageRank(
                    major.getMajorCode()
                ) << '\n';

        cout << "Best Rank: "
             << university.getBestRank(
                    major.getMajorCode()
                ) << '\n';
    }
}

// Main function
int main()
{
    UniversitySystem university;

    int choice;

    cout << "=== University Management System ===\n";

    do
    {
        cout << "\n1. Register Student\n";
        cout << "2. Confirm / Reject Student\n";
        cout << "3. Search & List Students\n";
        cout << "4. Build & Show Sections\n";
        cout << "5. Major Report\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            cout << "Invalid input.\n";
            continue;
        }

        try
        {
            switch (choice)
            {
            case 1:
                registerNewStudent(university);
                break;

            case 2:
                manageStudent(university);
                break;

            case 3:
                searchAndList(university);
                break;

            case 4:
                showSections(university);
                break;

            case 5:
                majorReport(university);
                break;

            case 0:
                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid choice.\n";
            }
        }
        catch (const UniversityError& error)
        {
            cout << "Error: "
                 << error.getMessage() << '\n';
        }

    } while (choice != 0);

    return 0;
}
