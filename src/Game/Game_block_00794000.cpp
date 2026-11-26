#include <intrin.h>
#include "CreatureProperty.h"  // verified class header (tools/adopt.py)

class CreaturePropertySimple {
public:
    char pad0[0x4c];
    float unk4C;
    float GetBase();
};

#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
class CreatureProperty;

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
    unsigned Count() const;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T* At(unsigned i) const;
};
}



class CreatureProperties {
public:
    ECBase::ECDynArray<CreatureProperty*> properties;
    ECBase::ECDynArray<CreatureProperty*> heroicProperties;
    bool dirty;
    void ClearAllModified();
};

namespace ECBase {
template <class T>
__forceinline unsigned ECDynArray<T>::Count() const {
    if (!first) return 0;
    return (unsigned)(last-first);
}

template <class T>
__forceinline T* ECDynArray<T>::At(unsigned i) const {
    if (i < size()) return &const_cast<ECDynArray*>(this)->operator[](i);
    return &s_default;
}
}

class CCCreature {
public:
    bool CanEquipItemInSlot(void* item, int slot, unsigned char* reason);
};

class Equipment {
public:
    int pad0[8];          // 0x00..0x1F
    CCCreature* owner;    // +0x20
    bool CanAdd(void* item, void* locationRecord);
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    int pad0[2];
};

class SlotItemLocation : public ItemLocation {
public:
    virtual ~SlotItemLocation();
    virtual void vf1C();
    virtual int SameKey(void* a, void* b);
    virtual int GetItemByIndex(unsigned int slot);
    virtual bool CanAdd(void* item, void* location);
    virtual bool CanRemove(void*item);
    virtual void SetItemAt(unsigned int itemId, void* position);
    virtual int RemoveItem(unsigned int itemId);
    virtual int GetItemCount();
    virtual bool ContainsItem(unsigned int itemId);
    virtual int GetItemAt(void* location);
    virtual int FindItemLocation(void* out, unsigned int itemId);
    virtual void FindLocationFor(void* out, int arg2);
    virtual void* CreateIterator();
    virtual void * PositionToLocation(void*outRecord, void*position);
    virtual void * LocationToPosition(void*outPosition, void*record);
    char pad0[0x18];
};

// From src/Game/0x00795A10_CreaturePropertySimple_GetBase.cpp
// FUNCTION: 0x00795A10
float CreaturePropertySimple::GetBase()
{
    return unk4C;
}

// From src/Game/0x00795DA0_CreatureProperties_ClearAllModified.cpp
// FUNCTION: 0x00795DA0
void CreatureProperties::ClearAllModified()
{
    unsigned short n = properties.Count();
    _ReadWriteBarrier();
    if (n > 0) {
        unsigned i = 0;
        unsigned count = n;
        do {
            if (*properties.At(i) != 0) {
                (*properties.At(i))->ClearModified();
            }
            ++i;
            --count;
        } while (count != 0);
    }
}

// From src/Game/0x007970D0_Equipment_CanAdd.cpp
// FUNCTION: 0x007970D0
bool Equipment::CanAdd(void* item, void* locationRecord)
{
    if (owner != 0) {
        int slot = *(int*)((char*)locationRecord + 8);
        return owner->CanEquipItemInSlot(item, slot, 0);
    }
    return false;
}

// From src/Game/0x00797420_SlotItemLocation_PositionToLocation.cpp
// FUNCTION: 0x00797420
void * SlotItemLocation::PositionToLocation(void* outRecord, void* position)
{
    int* out = (int*)outRecord;
    int x = (unsigned int)*(float*)position;
    int y = (unsigned int)*((float*)position + 1);
    out[0] = 0;
    out[1] = 0;
    out[2] = x;
    out[3] = y;
    out[4] = -1;
    out[5] = -1;
    return outRecord;
}
