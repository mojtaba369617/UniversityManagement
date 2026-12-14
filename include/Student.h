
#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>

// Gender of student
enum Gender
{
    Male,
    Female
};

// Admission status
enum Status
{
    Registered,
    Confirmed,
    Rejected
};

class Student
{
private:
    std::string nationalCode;
    std::string firstName;
    std::string lastName;
    Gender gender;
    std::string phoneNumber;
    int entranceRank;
    int majorCode;
    Status status;
    std::string studentNumber;

public:
    // Constructors
    Student();

    Student(std::string nationalCode,
            std::string firstName,
            std::string lastName,
            Gender gender,
            std::string phoneNumber,
            int entranceRank,
            int majorCode);

    // Getters
    std::string getNationalCode() const;
    std::string getFirstName() const;
    std::string getLastName() const;
    Gender getGender() const;
    std::string getPhoneNumber() const;
    int getEntranceRank() const;
    int getMajorCode() const;
    Status getStatus() const;
    std::string getStudentNumber() const;

    // Setters
    void setNationalCode(const std::string& code);
    void setFirstName(const std::string& name);
    void setLastName(const std::string& name);
    void setGender(Gender gender);
    void setPhoneNumber(const std::string& phone);
    void setEntranceRank(int rank);
    void setMajorCode(int code);
    void setStatus(Status status);
    void setStudentNumber(const std::string& number);

    // Operators
    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;

    friend std::ostream& operator<<(std::ostream& out,
                                    const Student& student);
};

#endif
