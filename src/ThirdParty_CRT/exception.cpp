#include "../../include/std/exception.h"

// FUNCTION: 0x008E0FB3
const char* std::exception::what() const
{
    char* message = this->message;
    if (message == 0)
        message = (char*)"Unknown exception";
    return message;
}

std::exception::exception() : message(0), _m_doFree(0) {}

