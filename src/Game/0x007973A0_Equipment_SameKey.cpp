#include "SmartData/Attribute.h"
// Candidate for 0x007973A0 Equipment::SameKey.



class Equipment {
public:
    int pad0[4];                                   // 0x00..0x0F
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> activeWeaponSet;          // +0x10
    int SameKey(void* recordA, void* recordB);
};

// FUNCTION: 0x007973A0
int Equipment::SameKey(void* recordA, void* recordB)
{
    unsigned int uVar1 = *(unsigned int*)((char*)recordA + 0xc);
    unsigned int uVar2;
    unsigned int uVar3;
    bool bVar4;
    if (uVar1 == 0xffffffff) {
        uVar2 = activeWeaponSet.Get();
        if (*(unsigned int*)((char*)recordB + 0xc) != uVar2) goto LAB_c3;
        goto LAB_d7;
    } else {
LAB_c3:
        uVar2 = *(unsigned int*)((char*)recordB + 0xc);
        if (uVar2 == 0xffffffff) {
            uVar3 = activeWeaponSet.Get();
            if (uVar1 == uVar3) goto LAB_d7;
        }
        bVar4 = (uVar1 == uVar2);
        goto LAB_e0;
    }
LAB_d7:
    bVar4 = true;
LAB_e0:
    if (*(int*)((char*)recordA + 8) == *(int*)((char*)recordB + 8) && bVar4) {
        return 1;
    }
    return 0;
}
