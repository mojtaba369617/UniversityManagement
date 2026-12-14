
#include "Major.h"

// Default constructor
Major::Major()
{
    majorCode = 0;
    majorName = "";
    capacity = 0;
}

// Parameterized constructor
Major::Major(int code, std::string name, int capacity)
{
    majorCode = code;
    majorName = name;
    this->capacity = capacity;
}

// Getters
int Major::getMajorCode() const
{
    return majorCode;
}

std::string Major::getMajorName() const
{
    return majorName;
}

int Major::getCapacity() const
{
    return capacity;
}

// Setters
void Major::setMajorCode(int code)
{
    majorCode = code;
}

void Major::setMajorName(const std::string& name)
{
    majorName = name;
}

void Major::setCapacity(int capacity)
{
    this->capacity = capacity;
}
