#include "SmartData/Attribute.h"
// Candidate for 0x00753E70 CCItem::GetModelObject.


typedef SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> SmartAttr;

#include "SlotItemLocation.h"


class AnimBaseWield {
public:
    char pad0[0x10];
    unsigned char flags;
    int GetWeapon(int slot);
};

class EffectsSub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual AnimBaseWield* GetAnimation();
};

class CCObject {
public:
    int pad0[0x1C];
    EffectsSub fx;
    char pad1[0xbe0 - 0x74];
    SmartAttr slotAttr;
    void* GetModelObject();
};

class CClientExoApp {
public:
    CCObject* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCItem {
public:
    virtual ~CCItem();
    char pad0[0x4A8 - 4];
    unsigned int wearerId;
    void* GetModelObject();
};

static inline bool ItemMatchesWearer(void* item, CCItem* self)
{
    SmartAttr* a = (SmartAttr*)((char*)item + 4);
    SmartAttr* b = (SmartAttr*)((char*)self + 4);
    return a->Get() == b->Get();
}

// FUNCTION: 0x00753E70
void* CCItem::GetModelObject()
{
    if (wearerId == 0xffffffff) {
        return 0;
    }
    CCObject* creature = g_clientExoApp->GetCreatureById(wearerId);
    char* s0 = (char*)creature->slotAttr.Get();
    void* i0 = ((SlotItemLocation*)(s0 + 0x24))->ItemIn(0);
    char* s1 = (char*)creature->slotAttr.Get();
    void* i1 = ((SlotItemLocation*)(s1 + 0x24))->ItemIn(1);
    char* s2 = (char*)creature->slotAttr.Get();
    void* i2 = ((SlotItemLocation*)(s2 + 0x24))->ItemIn(2);
    int slot = -1;
    if (i0 != 0 && ItemMatchesWearer(i0, this)) {
        slot = 3;
    } else if (i1 != 0 && ItemMatchesWearer(i1, this)) {
        slot = 4;
    } else if (i2 != 0 && ItemMatchesWearer(i2, this)) {
        slot = 4;
    }
    AnimBaseWield* anim = creature->fx.GetAnimation();
    if (anim == 0) {
        return 0;
    }
    if (slot != -1 && (anim->flags & 2) != 0) {
        return (void*)anim->GetWeapon(slot);
    }
    return creature->GetModelObject();
}
