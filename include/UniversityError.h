
#ifndef UNIVERSITY_ERROR_H
#define UNIVERSITY_ERROR_H

#include <string>

class UniversityError
{
private:
    std::string message;

public:
    // Constructor
    UniversityError(const std::string& msg);

    // Getter
    std::string getMessage() const;
};

#endif
