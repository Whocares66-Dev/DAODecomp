#include "../../include/ScriptVariableNames/Entry.h"

// From src/Core/0x004E7740_ScriptVariableNames_Entry_NameEquals_wcharptr.cpp
// FUNCTION: 0x004E7740
bool ScriptVariableNames::Entry::NameEquals_wcharptr(unsigned short *text) const
{
    return name == text;
}

// From src/Core/0x004E7750_ScriptVariableNames_Entry_NameEquals_wstring.cpp
// FUNCTION: 0x004E7750
bool ScriptVariableNames::Entry::NameEquals_wstring(void* other)
{
    return name == *(ECBase::ECString*)other;
}
