class CDataArrays {
public:
    CDataArrays(const CDataArrays& other);
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    void* integers;
    void* floats;
    void* flags;
    void* objects;
    void* strings;
    void* vectors;
    void* quaternions;
};

class CGameEffect : public CDataArrays {
public:
    CGameEffect(const CGameEffect& other);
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
    int engineStorage[8];
    int vfxHandle;
    int aoeObjectId;
};

// FUNCTION: 0x00A65130
CGameEffect::CGameEffect(const CGameEffect& other)
    : CDataArrays(other)
{
    id = other.id;
    effectType = other.effectType;
    durationType = other.durationType;
    duration = other.duration;
    elapsed = other.elapsed;
    animation = other.animation;
    animationPriority = other.animationPriority;
    flags = other.flags;
    creatorId = other.creatorId;
    abilityId = other.abilityId;
    invalid = other.invalid;
    syncState = other.syncState;
    started = other.started;
    ((CDataArrays*)engineStorage)->CDataArrays::CDataArrays(*(const CDataArrays*)other.engineStorage);
    vfxHandle = other.vfxHandle;
    aoeObjectId = other.aoeObjectId;
}
