
#include "Section.h"

// Default constructor
Section::Section()
{
    sectionId = "";
    studentCount = 0;
}

// Parameterized constructor
Section::Section(const std::string& id)
{
    sectionId = id;
    studentCount = 0;
}

// Getters
std::string Section::getSectionId() const
{
    return sectionId;
}

int Section::getStudentCount() const
{
    return studentCount;
}

Student Section::getStudent(int index) const
{
    if (index >= 0 && index < studentCount)
    {
        return students[index];
    }

    return Student();
}

// Add student operator
Section& Section::operator+=(const Student& student)
{
    if (studentCount < MAX_STUDENTS)
    {
        students[studentCount] = student;
        studentCount++;
    }

    return *this;
}
