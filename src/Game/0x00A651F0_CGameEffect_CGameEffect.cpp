// Candidate for 0x00A651F0 CGameEffect::~CGameEffect. Check: python tools/daocheck.py <this file>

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
};

// FUNCTION: 0x00A651F0
CGameEffect::~CGameEffect()
{
}
