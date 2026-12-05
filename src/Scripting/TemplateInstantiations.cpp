#include "CreatureProperty.h"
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
