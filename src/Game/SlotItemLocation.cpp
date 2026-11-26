#include "SlotItemLocation.h"
#include <map>
#include <xtree>
#include "SlotItemIteratorImpl.h"  // verified class header (tools/adopt.py)
#include "ItemLocation.h"

struct SlotLocationRecord {
    int pad0[2];
    unsigned int unk8;
    unsigned int unkC;
};


// From src/Game/0x00797490_SlotItemLocation_LocationToPosition.cpp
// FUNCTION: 0x00797490
void* SlotItemLocation::LocationToPosition(void* outPosition, void* record)
{
    float* __restrict out = (float*)outPosition;
    SlotLocationRecord* rec = (SlotLocationRecord*)record;
    out[0] = (float)rec->unk8;
    unsigned int b = rec->unkC;
    out[1] = (float)b;
    out[2] = 0.0f;
    return outPosition;
}

// From src/Game/0x00798410_SlotItemLocation_SlotItemLocation_constSlotItemLocation.cpp
// FUNCTION: 0x00798410
SlotItemLocation::SlotItemLocation(const SlotItemLocation& source)
    : ItemLocation(source), slots(source.slots), noSlot(source.noSlot)
{
}

// From src/Game/0x007F4DE0_SlotItemLocation_CreateIterator.cpp
// FUNCTION: 0x007F4DE0
void* SlotItemLocation::CreateIterator()
{
    return new SlotItemIteratorImpl(&slots);
}

// From src/Game/0x007F5290_SlotItemLocation_SlotItemLocation.cpp
// FUNCTION: 0x007F5290
SlotItemLocation::SlotItemLocation(void* owner, unsigned int invalidSlot)
    : ItemLocation((unsigned int)owner)
{
    noSlot = invalidSlot;
}
