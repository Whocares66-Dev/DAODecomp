#include "../../include/InputMapper/Entry.h"

// From src/Input/0x0087B630_InputMapper_Entry_Entry.cpp
// FUNCTION: 0x0087B630
InputMapper::Entry::Entry(unsigned int w, unsigned int s, std::wstring t, bool ignore)
	: word(w), state(s), text(t), ignoreModifiers(ignore)
{
}
