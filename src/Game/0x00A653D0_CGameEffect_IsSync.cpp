#include "CRules.h"  // verified class header (tools/adopt.py)






extern CRules* g_rules;

struct Stub {
    static int GetDword_0x34();
};

class CDataArrays {
public:
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int GetInteger(unsigned int index);
    int pad4[7];
};

class CGameEffect : public CDataArrays {
public:
    virtual ~CGameEffect();
    int id;
    int effectType;
    int durationType;
    int duration;
    int elapsed;
    int animation;
    int animationPriority;
    int flags;
    int creatorId;
    int abilityId;
    int invalid;
    int syncState;
    unsigned char started;
    int pad54;
    CDataArrays engineParams;
    int vfxHandle;
    int aoeObjectId;

    int GetAnimationPriority();
    bool IsSync();
};

// FUNCTION: 0x00A653D0
bool CGameEffect::IsSync()
{
    float f;
    if (syncState != -1)
        return syncState == 1;
    syncState = 0;
    if (effectType == 7) {
        syncState = GetInteger(0) > 0;
    } else {
    int ability = abilityId;
    if (ability != 0) {
        if (GetAnimationPriority() > 0) {
            if (Stub::GetDword_0x34() != 0) {
                C2DASource* table = g_rules->gdaStore->FindTable(0x65);
                if (table != 0) {
                    if (table->GetFloatByRowId(ability, 0x414a699c, &f)) {
                        int nv;
                        if (f > 0.0f)
                            nv = 1;
                        else
                            nv = 0;
                        syncState = nv;
                    }
                }
            }
        }
    }
    }
    return syncState == 1;
}
