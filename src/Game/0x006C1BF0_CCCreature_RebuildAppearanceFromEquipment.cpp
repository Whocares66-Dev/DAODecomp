// Candidate for 0x006C1BF0 CCCreature::RebuildAppearanceFromEquipment.

#include "ItemIteratorImpl.h"  // verified class header (tools/adopt.py)
#include "ItemIteratorHandle.h"  // verified class header (tools/adopt.py)
class CAppearance;
class ItemContainer;
class ScriptBackend;

class Equipment {
public:
    int GetActiveWeaponSet();
};

namespace SmartData {
template<class T> class Attribute {
public:
    T Get();
};
}



class AppearanceItemIteratorHandle : public ItemIteratorHandle {
public:
    int* CopyPointeeVfunc6Struct24(void* out);
};

class __declspec(align(16)) CAppearance {
public:
    char pad0[0x1e0];
    CAppearance();
    virtual ~CAppearance();
    void CopyFrom(const CAppearance* src);
    void ClearSlots();
    int IsDifferentFrom(const CAppearance* other);
    void SetSlotFromItem(unsigned int inv_slot, const void* item);
};

class CCCreature {
public:
    int pad0[0x7b0 / 4];
    CAppearance* appearance;          // 0x7B0
    int pad1;                         // 0x7B4
    CAppearance* appearanceSnapshot;  // 0x7B8
    int pad2[(0xbe0 - 0x7bc) / 4];
    SmartData::Attribute<Equipment*> equipment;  // 0xBE0

    int RebuildAppearanceFromEquipment();
    unsigned char SetAppearance(CAppearance* app, int a, int b, int c);
    void ReapplyGoreThreshold(CAppearance* app);
    bool ApplyGoreLevel(ScriptBackend* backend);
};

// FUNCTION: 0x006C1BF0
int CCCreature::RebuildAppearanceFromEquipment()
{
    if (appearanceSnapshot == 0)
        return 0;
    int result = 1;
    CAppearance local;
    local.CopyFrom(appearance);
    local.ClearSlots();

    int activeSet = equipment.Get()->GetActiveWeaponSet();
    {
        ItemIteratorHandle it((ItemContainer*)equipment.Get());
        int buf1[6];
        int buf2[6];
        while (it.handle ? (unsigned char)((ItemIteratorImpl*)it.handle)->IsValid() : false)
        {
            void* item;
            if (it.handle != 0)
                item = ((ItemIteratorImpl*)it.handle)->Current();
            else
                item = 0;
            int* s = ((AppearanceItemIteratorHandle*)&it)->CopyPointeeVfunc6Struct24(buf1);
            int slotSet = s[3];
            if (item != 0 && (slotSet == -1 || slotSet == activeSet))
            {
                local.SetSlotFromItem(((AppearanceItemIteratorHandle*)&it)->CopyPointeeVfunc6Struct24(buf2)[2],
                                      it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0);
            }
            if (it.handle)
                ((ItemIteratorImpl*)it.handle)->Next();

        }
    }

    if (local.IsDifferentFrom(appearance))
    {
        appearance->CopyFrom(&local);
        result = SetAppearance(appearance, 0, 0, 0);
        ReapplyGoreThreshold(appearance);
        ApplyGoreLevel((ScriptBackend*)appearance);
    }

    if (appearanceSnapshot != 0)
    {
        delete appearanceSnapshot;
        appearanceSnapshot = 0;
    }
    return result;
}
