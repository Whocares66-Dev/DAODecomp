#include "PCH/CorePCH.h"
#include "ScriptVariableNames/Entry.h"

// From src/Core/0x004E7740_ScriptVariableNames_Entry_NameEquals_wcharptr.cpp
// FUNCTION: 0x004E7740
bool ScriptVariableNames::Entry::NameEquals_wcharptr(unsigned short *text) const
{
    // ECString::operator==(const wchar_t*) is declared non-const in ECString.h
    // (recorded for its owner).
    return const_cast<ECBase::ECString &>(name) == (const wchar_t *)text;
}

// From src/Core/0x004E7750_ScriptVariableNames_Entry_NameEquals_wstring.cpp
// FUNCTION: 0x004E7750
bool ScriptVariableNames::Entry::NameEquals_wstring(void *other)
{
    return name == *(ECBase::ECString *)other;
}

// folded in the exe with 0x00403C70
const ECBase::ECString &ScriptVariableNames::Entry::GetName() const
{
    return name;
}
