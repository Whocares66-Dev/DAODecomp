// Candidate for 0x00765470 GameModePartyPicker::StageEntry::SetTint.

class CCCreature;

class TintTarget {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void SetTintVec(const float* rgb, int flags);
    virtual void SetAmount(float amount);
};

class TintSource {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual TintTarget* GetTintTarget();
};

class CCCreature {
public:
    char pad0[0x70];
    TintSource tint;
};

namespace GameModePartyPicker {
class StageEntry {
public:
    unsigned int creature;
    CCCreature* clone;
    int state;
    int sortKey;
    bool isLeader;
    int addAnimation;
    int removeAnimation;
    int addSound;
    int removeSound;
    int slot;
    int stature;
    int vfx;
    int vfxHandle;

    void SetTint(float r, float g, float b, float amount);
};
}

using GameModePartyPicker::StageEntry;

// FUNCTION: 0x00765470
void StageEntry::SetTint(float r, float g, float b, float amount)
{
    TintTarget* t = clone->tint.GetTintTarget();
    if (t != 0) {
        t->SetTintVec(&r, 0);
        t->SetAmount(amount);
    }
}
