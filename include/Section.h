
#ifndef SECTION_H
#define SECTION_H

#include <string>
#include "Student.h"

class Section
{
private:
    static const int MAX_STUDENTS = 20;

    std::string sectionId;
    Student students[MAX_STUDENTS];
    int studentCount;

public:
    // Constructor
    Section();

    Section(const std::string& id);

    // Getters
    std::string getSectionId() const;
    int getStudentCount() const;
    Student getStudent(int index) const;

    // Add student operator
    Section& operator+=(const Student& student);
};

#endif
