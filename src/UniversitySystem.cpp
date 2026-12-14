
#include "UniversitySystem.h"

#include <string>

// Static counters: one counter for each major
int UniversitySystem::nextSerial[3] = {1, 1, 1};

// Constructor
UniversitySystem::UniversitySystem()
{
    studentCount = 0;

    majors[0] = Major(11, "Computer Engineering", 40);
    majors[1] = Major(12, "Electrical Engineering", 40);
    majors[2] = Major(13, "Mechanical Engineering", 30);
}

// Find major index
int UniversitySystem::findMajorIndex(int majorCode) const
{
    for (int i = 0; i < MAX_MAJORS; i++)
    {
        if (majors[i].getMajorCode() == majorCode)
            return i;
    }

    return -1;
}

// Register student
void UniversitySystem::registerStudent(const Student& student)
{
    std::string code = student.getNationalCode();
    std::string first = student.getFirstName();
    std::string last = student.getLastName();
    std::string phone = student.getPhoneNumber();

    // Check national code
    if (code.length() != 10)
        throw UniversityError("National code must contain 10 digits.");

    for (char c : code)
    {
        if (c < '0' || c > '9')
            throw UniversityError("National code must contain digits only.");
    }

    if (findStudent(code) != -1)
        throw UniversityError("National code already exists.");

    // Check names
    if (first.empty() || last.empty())
        throw UniversityError("Name cannot be empty.");

    if (first.find(',') != std::string::npos ||
        last.find(',') != std::string::npos)
        throw UniversityError("Name cannot contain comma.");

    // Check gender
    if (student.getGender() != Male &&
        student.getGender() != Female)
        throw UniversityError("Invalid gender.");

    // Check phone number
    if (phone.length() != 11 ||
        phone[0] != '0' ||
        phone[1] != '9')
        throw UniversityError("Invalid phone number.");

    for (char c : phone)
    {
        if (c < '0' || c > '9')
            throw UniversityError("Phone must contain digits only.");
    }

    // Check entrance rank
    if (student.getEntranceRank() <= 0)
        throw UniversityError("Entrance rank must be positive.");

    // Check major
    int majorIndex = findMajorIndex(student.getMajorCode());

    if (majorIndex == -1)
        throw UniversityError("Invalid major code.");

    // Check major capacity
    int registeredCount = 0;

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].getMajorCode() == student.getMajorCode() &&
            students[i].getStatus() != Rejected)
        {
            registeredCount++;
        }
    }

    if (registeredCount >= majors[majorIndex].getCapacity())
        throw UniversityError("Major capacity is full.");

    // Check total capacity
    if (studentCount >= MAX_STUDENTS)
        throw UniversityError("Student list is full.");

    Student newStudent = student;
    newStudent.setStatus(Registered);
    newStudent.setStudentNumber("");

    students[studentCount] = newStudent;
    studentCount++;
}

// Confirm student and generate student number
void UniversitySystem::confirmStudent(const std::string& nationalCode)
{
    int index = findStudent(nationalCode);

    if (index == -1)
        throw UniversityError("Student not found.");

    if (students[index].getStatus() != Registered)
        throw UniversityError("Only registered students can be confirmed.");

    int majorIndex = findMajorIndex(students[index].getMajorCode());

    if (majorIndex == -1)
        throw UniversityError("Invalid major.");

    int serial = nextSerial[majorIndex];

    std::string serialText = std::to_string(serial);

    while (serialText.length() < 3)
        serialText = "0" + serialText;

    std::string studentNumber =
        "405" +
        std::to_string(students[index].getMajorCode()) +
        serialText;

    students[index].setStudentNumber(studentNumber);
    students[index].setStatus(Confirmed);

    nextSerial[majorIndex]++;
}

// Reject student
void UniversitySystem::rejectStudent(const std::string& nationalCode)
{
    int index = findStudent(nationalCode);

    if (index == -1)
        throw UniversityError("Student not found.");

    if (students[index].getStatus() == Rejected)
        throw UniversityError("Student is already rejected.");

    students[index].setStatus(Rejected);
}

// Find student by national code
int UniversitySystem::findStudent(const std::string& nationalCode) const
{
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].getNationalCode() == nationalCode)
            return i;
    }

    return -1;
}

// Get student count
int UniversitySystem::getStudentCount() const
{
    return studentCount;
}

// Get student by index
Student UniversitySystem::getStudent(int index) const
{
    if (index < 0 || index >= studentCount)
        throw UniversityError("Invalid student index.");

    return students[index];
}

// Get major by index
Major UniversitySystem::getMajor(int index) const
{
    if (index < 0 || index >= MAX_MAJORS)
        throw UniversityError("Invalid major index.");

    return majors[index];
}

// Build class sections
int UniversitySystem::buildSections(
    int majorCode,
    Section sections[],
    int maxSections) const
{
    if (findMajorIndex(majorCode) == -1)
        throw UniversityError("Invalid major code.");

    Student confirmedStudents[MAX_STUDENTS];
    int count = 0;

    // Collect confirmed students
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].getMajorCode() == majorCode &&
            students[i].getStatus() == Confirmed)
        {
            confirmedStudents[count] = students[i];
            count++;
        }
    }

    if (count == 0)
        return 0;

    // Calculate number of sections
    int sectionCount = (count + 19) / 20;

    if (sectionCount > maxSections)
        throw UniversityError("Not enough section space.");

    // Sort students by entrance rank
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (confirmedStudents[j + 1] < confirmedStudents[j])
            {
                Student temp = confirmedStudents[j];
                confirmedStudents[j] = confirmedStudents[j + 1];
                confirmedStudents[j + 1] = temp;
            }
        }
    }

    // Create sections
    for (int i = 0; i < sectionCount; i++)
    {
        std::string sectionId =
    std::string(1, char('A' + i)) + "-" +
    std::to_string(majorCode);

        sections[i] = Section(sectionId);
    }

    // Distribute students in rotation
    for (int i = 0; i < count; i++)
    {
        sections[i % sectionCount] += confirmedStudents[i];
    }

    return sectionCount;
}

// Count confirmed students in a major
int UniversitySystem::getConfirmedCount(int majorCode) const
{
    int count = 0;

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].getMajorCode() == majorCode &&
            students[i].getStatus() == Confirmed)
        {
            count++;
        }
    }

    return count;
}

// Calculate average entrance rank
double UniversitySystem::getAverageRank(int majorCode) const
{
    int count = 0;
    double total = 0;

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].getMajorCode() == majorCode &&
            students[i].getStatus() == Confirmed)
        {
            total += students[i].getEntranceRank();
            count++;
        }
    }

    if (count == 0)
        return 0;

    return total / count;
}

// Find best entrance rank
int UniversitySystem::getBestRank(int majorCode) const
{
    int bestRank = 0;

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].getMajorCode() == majorCode &&
            students[i].getStatus() == Confirmed)
        {
            if (bestRank == 0 ||
                students[i].getEntranceRank() < bestRank)
            {
                bestRank = students[i].getEntranceRank();
            }
        }
    }

    return bestRank;
}
