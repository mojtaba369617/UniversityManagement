
#include "Student.h"

// Default constructor
Student::Student()
{
    nationalCode = "";
    firstName = "";
    lastName = "";
    gender = Male;
    phoneNumber = "";
    entranceRank = 0;
    majorCode = 0;
    status = Registered;
    studentNumber = "";
}

// Parameterized constructor
Student::Student(std::string nationalCode,
                 std::string firstName,
                 std::string lastName,
                 Gender gender,
                 std::string phoneNumber,
                 int entranceRank,
                 int majorCode)
{
    this->nationalCode = nationalCode;
    this->firstName = firstName;
    this->lastName = lastName;
    this->gender = gender;
    this->phoneNumber = phoneNumber;
    this->entranceRank = entranceRank;
    this->majorCode = majorCode;
    this->status = Registered;
    this->studentNumber = "";
}

// Getters
std::string Student::getNationalCode() const
{
    return nationalCode;
}

std::string Student::getFirstName() const
{
    return firstName;
}

std::string Student::getLastName() const
{
    return lastName;
}

Gender Student::getGender() const
{
    return gender;
}

std::string Student::getPhoneNumber() const
{
    return phoneNumber;
}

int Student::getEntranceRank() const
{
    return entranceRank;
}

int Student::getMajorCode() const
{
    return majorCode;
}

Status Student::getStatus() const
{
    return status;
}

std::string Student::getStudentNumber() const
{
    return studentNumber;
}

// Setters
void Student::setNationalCode(const std::string& code)
{
    nationalCode = code;
}

void Student::setFirstName(const std::string& name)
{
    firstName = name;
}

void Student::setLastName(const std::string& name)
{
    lastName = name;
}

void Student::setGender(Gender gender)
{
    this->gender = gender;
}

void Student::setPhoneNumber(const std::string& phone)
{
    phoneNumber = phone;
}

void Student::setEntranceRank(int rank)
{
    entranceRank = rank;
}

void Student::setMajorCode(int code)
{
    majorCode = code;
}

void Student::setStatus(Status status)
{
    this->status = status;
}

void Student::setStudentNumber(const std::string& number)
{
    studentNumber = number;
}

// Compare students by national code
bool Student::operator==(const Student& other) const
{
    return nationalCode == other.nationalCode;
}

// Compare students by entrance rank
bool Student::operator<(const Student& other) const
{
    return entranceRank < other.entranceRank;
}

// Display student information
std::ostream& operator<<(std::ostream& out,
                         const Student& student)
{
    out << "National Code: " << student.nationalCode << '\n';
    out << "Name: " << student.firstName << " "
        << student.lastName << '\n';
    out << "Phone: " << student.phoneNumber << '\n';
    out << "Entrance Rank: " << student.entranceRank << '\n';
    out << "Major Code: " << student.majorCode << '\n';
    out << "Student Number: " << student.studentNumber << '\n';

    return out;
}
