
#include "UniversityError.h"

// Constructor
UniversityError::UniversityError(const std::string& msg)
{
    message = msg;
}

// Getter
std::string UniversityError::getMessage() const
{
    return message;
}
