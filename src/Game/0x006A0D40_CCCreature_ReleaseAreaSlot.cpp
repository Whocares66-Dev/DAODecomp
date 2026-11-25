#include "SmartData/Attribute.h"
// Candidate for 0x006A0D40 CCCreature::ReleaseAreaSlot.

class CCArea {
public:
    void StopVfxByKey(int key);
};

class AreaBase {
public:
    virtual void vf0();
    virtual void vf4();
    virtual CCArea* vf8();
};



class CCCreature {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual AreaBase* GetArea();

    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;      // 0x004
    int pad0[(0xA14 - 0x14) / 4];
    int pooledVfxHandle;             // 0xA14

    void ReleaseAreaSlot();
};

// FUNCTION: 0x006A0D40
void CCCreature::ReleaseAreaSlot()
{
    if (pooledVfxHandle != -1)
    {
        if (GetArea() != 0)
        {
            CCArea* area = GetArea()->vf8();
            if (area != 0)
            {
                int key = attr4.Get();
                area->StopVfxByKey(key);
            }
        }
        pooledVfxHandle = -1;
    }
}
