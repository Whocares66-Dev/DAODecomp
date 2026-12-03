#include "Input/InputNameTable.h"
// FUNCTION: 0x005206A0
int Input::InputNameTable::GetId(const ECBase::ECString &name)
{
    if (map.map.find(name) == map.map.end())
        return 0;
    return (int)map.map[name];
}
// FUNCTION: 0x00521760
Input::InputNameTable::InputNameTable() : Online::TextTable(ECBase::ECString()), map(0)
{
}
// FUNCTION: 0x005217D0
Input::InputNameTable *Input::InputNameTable::Get()
{
    static InputNameTable s_instance;
    return &s_instance;
}

// the exe folds this body with InputNames::~InputNames (0x008822F0)
Input::InputNameTable::~InputNameTable()
{
}
