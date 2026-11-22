// Candidate for 0x007582C0 CCItem::CloneObject. Check: python tools/daocheck.py <this file>

#include "CItem.h"

class CCBase {
public:
    virtual ~CCBase();
    char pad0[0x14];
};

class CCItem : public CCBase, public CItem {
public:
    CCItem(const CCItem& other);
    void* CloneObject();
    char pad2[0x700 - 0x18 - 0x68];
};

// FUNCTION: 0x007582C0
void* CCItem::CloneObject()
{
    // This entry point receives the secondary CItem subobject pointer.
    return new CCItem(*(CCItem*)((char*)this - 0x18));
}
