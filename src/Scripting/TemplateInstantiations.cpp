#include "PCH/ScriptingPCH.h"
#include "CreatureProperty.h"
#include "CCParty.h"
#include "CreatureProperties.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

// From src/Scripting/0x006316D0_CCParty_IsSelected.cpp
// FUNCTION: 0x006316D0
bool CCParty::IsSelected(unsigned int id)
{
    if (id != 0xffffffff)
    {
        return selectedIds.VectorContains(id);
    }
    return false;
}
