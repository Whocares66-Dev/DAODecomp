// Candidate for 0x006BC340 CCCreature::ClearHandItemStealth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCItem {
public:
    bool ApplyLastOnHitPropertyVfx(void* outer_item);
};

#include "CCCreature.h"


// FUNCTION: 0x006BC340
void CCCreature::ClearHandItemStealth(void* item)
{
    RemoveItemStealthEffect(item);
    reinterpret_cast<CCItem*>(item)->ApplyLastOnHitPropertyVfx(item);
}
