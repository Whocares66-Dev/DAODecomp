// Candidate for 0x00752C80 CCItem::GetShowMaterial. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.


// FUNCTION: 0x00752C80
#include "CCItem.h"
bool CCItem::GetShowMaterial()
{
    return showMaterial != 0;
}
