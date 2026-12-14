
#ifndef UNIVERSITY_SYSTEM_H
#define UNIVERSITY_SYSTEM_H

#include <string>
#include "Student.h"
#include "Major.h"
#include "Section.h"
#include "UniversityError.h"

class UniversitySystem
{
private:
    static const int MAX_STUDENTS = 100;
    static const int MAX_MAJORS = 3;

    Major majors[MAX_MAJORS];
    Student students[MAX_STUDENTS];

    int studentCount;

    static int nextSerial[3];

    int findMajorIndex(int majorCode) const;

public:
    // Constructor
    UniversitySystem();

    // Student management
    void registerStudent(const Student& student);
    void confirmStudent(const std::string& nationalCode);
    void rejectStudent(const std::string& nationalCode);

    // Search and list
    int findStudent(const std::string& nationalCode) const;
    int getStudentCount() const;
    Student getStudent(int index) const;

    // Major information
    Major getMajor(int index) const;

    // Section grouping
    int buildSections(int majorCode,
                      Section sections[],
                      int maxSections) const;

    // Major statistics
    int getConfirmedCount(int majorCode) const;
    double getAverageRank(int majorCode) const;
    int getBestRank(int majorCode) const;
};

#endif
