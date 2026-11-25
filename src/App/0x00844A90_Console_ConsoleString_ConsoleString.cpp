// Candidate for 0x00844A90 Console::ConsoleString::~ConsoleString. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Console/ConsoleString.h"
#include <string>




template<> std::basic_string<wchar_t>::~basic_string();

// FUNCTION: 0x00844A90
Console::ConsoleString::~ConsoleString()
{
}
