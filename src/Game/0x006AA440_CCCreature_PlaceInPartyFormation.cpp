#include "SmartData/Attribute.h"
// Candidate for 0x006AA440 CCCreature::PlaceInPartyFormation.



class CCParty {
public:
    int GetFollowerSlot(unsigned int a, unsigned int b);
};

namespace PartyFollow {
void __cdecl SlotLocation(unsigned int objectId, float *leaderPos, float *leaderDir, int slot,
                          void *follower, void *movement, float *out, char arrival);
}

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
    virtual void *GetArea();

    bool InPartyByte();
    bool IsControlled();
    CCParty *GetParty();

    bool PlaceInPartyFormation(CCCreature *controlled, float *arg);

    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;      // 0x004
    int pad0[(0x120 - 0x14) / 4];
    int pos120[4];                   // 0x120
    int ori130[4];                   // 0x130
};

__declspec(noinline) bool CCCreature::InPartyByte() { return true; }
__declspec(noinline) bool CCCreature::IsControlled() { return false; }

// FUNCTION: 0x006AA440
bool CCCreature::PlaceInPartyFormation(CCCreature *controlled, float *arg)
{
    if (InPartyByte())
    {
        if (!IsControlled())
        {
            unsigned int a = controlled->attr4.Get();
            unsigned int b = attr4.Get();
            int slot = GetParty()->GetFollowerSlot(b, a);
            unsigned int c = controlled->attr4.Get();
            PartyFollow::SlotLocation(c, (float *)controlled->pos120, (float *)controlled->ori130,
                                      slot, this, GetArea(), arg, 1);
            return true;
        }
    }
    return false;
}
