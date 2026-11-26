// Candidate for 0x0079C450 CreaturePropertySimple::ClearModified. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CreatureProperty.h"  // verified class header (tools/adopt.py)
#include "DerivedFunctionality.h"




class CreaturePropertySimple : public CreatureProperty, public DerivedFunctionality {
public:
    float base;           // +0x4C
    float baseAsCleared;  // +0x50

    virtual void ClearModified();
};

__declspec(noinline) void CreatureProperty::ClearModified()
{
    minimumAsCleared = minimum;
    maximumAsCleared = maximum;
}

// FUNCTION: 0x0079C450
void CreaturePropertySimple::ClearModified()
{
    CreatureProperty::ClearModified();
    baseAsCleared = base;
}
