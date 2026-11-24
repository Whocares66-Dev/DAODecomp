// Candidate for 0x00752D60 CCItem::IsCurrentVfxProperty. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.


// FUNCTION: 0x00752D60
#include "CCItem.h"
bool CCItem::IsCurrentVfxProperty(int propertyId)
{
    return propertyId == currentVfxPropertyId;
}
