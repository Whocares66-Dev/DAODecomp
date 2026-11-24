// Candidate for 0x006A4440 CCItem::IsDroppableByte. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.


// FUNCTION: 0x006A4440
#include "CCItem.h"
unsigned char CCItem::IsDroppableByte(CCItem* item)
{
    return item->droppable;
}
