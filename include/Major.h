
#ifndef MAJOR_H
#define MAJOR_H

#include <string>

class Major
{
private:
    int majorCode;
    std::string majorName;
    int capacity;

public:
    // Constructor
    Major();

    Major(int code, std::string name, int capacity);

    // Getters
    int getMajorCode() const;
    std::string getMajorName() const;
    int getCapacity() const;

    // Setters
    void setMajorCode(int code);
    void setMajorName(const std::string& name);
    void setCapacity(int capacity);
};

#endif
