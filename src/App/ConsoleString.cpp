#include "Console/ConsoleString.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <string>

template<> std::basic_string<wchar_t>::~basic_string();


// From src/App/0x008449A0_Console_ConsoleString_SetText.cpp
// FUNCTION: 0x008449A0
void Console::ConsoleString::SetText(const wchar_t* text)
{
    str.Assign(text);
}

// From src/App/0x00844A80_Console_ConsoleString_GetColor.cpp
// FUNCTION: 0x00844A80
int* Console::ConsoleString::GetColor()
{
    return &unk28;
}

// From src/App/0x00844A90_Console_ConsoleString_ConsoleString.cpp
// FUNCTION: 0x00844A90
Console::ConsoleString::~ConsoleString()
{
}
