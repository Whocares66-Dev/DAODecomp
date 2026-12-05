#include "PCH/CorePCH.h"
#include "InputMapper.h"
#include "InputMapper/Entry.h"

// From src/Input/0x0087B630_InputMapper_Entry_Entry.cpp
// FUNCTION: 0x0087B630
InputMapper::Entry::Entry(unsigned int w, unsigned int s, ECBase::ECString t, bool ignore)
    : word(w), state(s), text(t), ignoreModifiers(ignore)
{
}

// FUNCTION: 0x0087B6B0 std::vector<InputMapper::Entry>::size
template std::vector<InputMapper::Entry>::size_type std::vector<InputMapper::Entry>::size() const;
