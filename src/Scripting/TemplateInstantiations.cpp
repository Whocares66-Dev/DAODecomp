#include "CreatureProperty.h" // verified class header (tools/adopt.py)
#include "CCParty.h"
#include "CreatureProperties.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

// The script ABI consumes the integer result of slot zero (vf00 in the header).
__forceinline int GetPropertyType(CreatureProperty *property)
{
    typedef int(__thiscall * PropertyTypeGetter)(CreatureProperty *);
    return (**reinterpret_cast<PropertyTypeGetter **>(property))(property);
}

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

// From
// src/Scripting/0x0066C770_CreatureProperties_ForScript_GetCreaturePropertyType.cpp
// FUNCTION: 0x0066C770
int CreatureProperties::ForScript_GetCreaturePropertyType(unsigned int id)
{
    if (id < 1000 && id < size() && *GetOrDefault(id))
    {
        return GetPropertyType(*GetProperty(id));
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.size() &&
             *((CreatureProperties *)&heroicProperties)->GetProperty(id - 1000))
    {
        return GetPropertyType(*((CreatureProperties *)&heroicProperties)->GetProperty(id - 1000));
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.size() && *s_partyProperties.GetOrDefault(id - 2000))
    {
        return GetPropertyType(*((CreatureProperties *)&s_partyProperties)->GetProperty(id - 2000));
    }
    return 0;
}
