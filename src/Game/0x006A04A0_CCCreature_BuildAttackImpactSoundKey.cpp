// Candidate for 0x006A04A0 CCCreature::BuildAttackImpactSoundKey.

#include "AttackRecord.h"  // verified class header (tools/adopt.py)
class AttackTarget {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void* vf9();
};

class CCCreature {
public:
    bool SwingIsMainHand(void* event);
    unsigned int GetHandWeaponSoundMaterial(void* event, unsigned char* hand);
    void* GetMainHandAttackRecord();
    void* GetOffHandAttackRecord();
    bool BuildAttackImpactSoundKey(void* event, void* key);
};

// FUNCTION: 0x006A04A0
bool CCCreature::BuildAttackImpactSoundKey(void* event, void* key)
{
    unsigned int uVar5 = 0;
    unsigned int uVar4 = 0;
    unsigned int local = 0;
    void* record;
    if (SwingIsMainHand(event))
    {
        record = GetMainHandAttackRecord();
    }
    else
    {
        record = GetOffHandAttackRecord();
    }
    if (record != 0)
    {
        int type = *(int*)record;
        if (type == 0 || type == 3 || type == 8)
        {
            return true;
        }
        typedef void* (__thiscall *GetTargetCall)(CCCreature*, void*);
        AttackTarget* target = (AttackTarget*)((GetTargetCall)&AttackRecord::GetTarget)(this, record);
        if (target != 0)
        {
            if (target->vf4() != 0)
            {
                uVar4 = *(unsigned int*)((char*)target->vf4() + 0x930);
                uVar5 = 0x9a;
                local = GetHandWeaponSoundMaterial(event, 0);
            }
            else
            {
                if (target->vf9() != 0)
                {
                    uVar4 = GetHandWeaponSoundMaterial(event, 0);
                    uVar5 = 0x5d;
                    local = *(unsigned short*)((char*)target->vf9() + 0x4f0);
                }
            }
        }
    }
    unsigned int* k = (unsigned int*)key;
    k[0] = 4;
    k[1] = uVar5;
    k[2] = uVar4;
    k[3] = local;
    return true;
}
