#include "../../include/std/exception.h"

// FUNCTION: 0x008E0FB3
const char* std::exception::what() const
{
    const char* message = _m_what;
    if (message == 0)
        message = "Unknown exception";
    return message;
}

std::exception::exception() : _m_what(0), _m_doFree(0) {}

