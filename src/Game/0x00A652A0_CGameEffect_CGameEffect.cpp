class CDataArrays {
public:
    CDataArrays();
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
    CGameEffect(int type);
    virtual ~CGameEffect();
    static int s_nextEffectId;
    void ReadEffectRow();
    static __forceinline int NextEffectId() {
        if (s_nextEffectId == -1) s_nextEffectId = 1;
        return s_nextEffectId++;
    }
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
    char pad51[3];
    CDataArrays engineParams;
    int vfxHandle;
    int aoeObjectId;
};

// FUNCTION: 0x00A652A0
CGameEffect::CGameEffect(int type) : id(0), effectType(type), durationType(0), duration(0),
    elapsed(0), animation(0), animationPriority(0), flags(0), creatorId(-1), abilityId(0),
    invalid(0), syncState(-1), started(0), vfxHandle(-1), aoeObjectId(-1)
{
    if (effectType != 0) {
        id = NextEffectId();
        ReadEffectRow();
    }
}
