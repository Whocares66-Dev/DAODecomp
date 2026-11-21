// Candidate for 0x006C1BF0 CCCreature::RebuildAppearanceFromEquipment.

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

class ItemIteratorImpl {
public:
    virtual void vf0();
    virtual void Next();
    virtual void vf8();
    virtual bool IsValid();
    virtual void* Current();
};

class ItemIteratorHandle {
public:
    ItemIteratorHandle(ItemContainer* container);
    ~ItemIteratorHandle();
    ItemIteratorImpl* handle;
    int* CopyPointeeVfunc6Struct24(void* out);
    __forceinline bool IsValid() const { return handle ? handle->IsValid() : false; }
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
        while (it.IsValid())
        {
            void* item;
            if (it.handle != 0)
                item = it.handle->Current();
            else
                item = 0;
            int* s = it.CopyPointeeVfunc6Struct24(buf1);
            int slotSet = s[3];
            if (item != 0 && (slotSet == -1 || slotSet == activeSet))
            {
                local.SetSlotFromItem(it.CopyPointeeVfunc6Struct24(buf2)[2],
                                      it.handle ? it.handle->Current() : 0);
            }
            if (it.handle)
                it.handle->Next();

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
