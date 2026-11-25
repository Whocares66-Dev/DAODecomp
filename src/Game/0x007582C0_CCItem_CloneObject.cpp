// Candidate for 0x007582C0 CCItem::CloneObject. Check: python tools/daocheck.py <this file>

#include "CCItem.h"
#include "CItem.h"

// FUNCTION: 0x007582C0
CCItem* CCItem::Clone()
{
    // The covariant override's body sits in slot 5 of the table at +0x18 and receives that subobject's pointer.
    return new CCItem(*this);
}
