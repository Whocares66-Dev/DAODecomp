class C2DASource {
public:
    virtual ~C2DASource();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void GetIntByRowId(int rowId, unsigned int columnHash, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int pad0;
    GdaStore* gdaStore;
};

extern CRules* g_rules;

class CDataArrays {
public:
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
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
    CDataArrays engineParams;
    int vfxHandle;
    int aoeObjectId;

    void ReadEffectRow();
};

// FUNCTION: 0x00A650C0
void CGameEffect::ReadEffectRow()
{
    C2DASource* table = g_rules->gdaStore->FindTable(0x88);
    if (table != 0 && effectType >= 0xc) {
        table->GetIntByRowId(effectType, 0x76e5bbcb, &animationPriority);
        table->GetIntByRowId(effectType, 0x43c8d895, &animation);
        table->GetIntByRowId(effectType, 0xd97c90c5, &flags);
    }
}
