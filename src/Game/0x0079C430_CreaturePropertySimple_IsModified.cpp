#include "CreatureProperty.h"  // verified class header (tools/adopt.py)
#include "DerivedFunctionality.h"




class CreaturePropertySimple : public CreatureProperty, public DerivedFunctionality {
public:
    float base;           // +0x4C
    float baseAsCleared;  // +0x50

    bool IsModified();
};

__declspec(noinline) bool CreatureProperty::IsModified()
{
    return minimum != minimumAsCleared || maximum != maximumAsCleared;
}

// FUNCTION: 0x0079C430
bool CreaturePropertySimple::IsModified()
{
    if (CreatureProperty::IsModified() || base != baseAsCleared)
        return true;
    return false;
}
