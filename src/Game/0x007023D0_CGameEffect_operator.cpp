class CDataArrays {
public:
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

    void* operator=(const void* source);
};

// FUNCTION: 0x007023D0
void* CGameEffect::operator=(const void* source)
{
    CGameEffect* s = (CGameEffect*)source;
    CDataArrays::integers = s->CDataArrays::integers;
    CDataArrays::floats = s->CDataArrays::floats;
    CDataArrays::flags = s->CDataArrays::flags;
    CDataArrays::objects = s->CDataArrays::objects;
    CDataArrays::strings = s->CDataArrays::strings;
    CDataArrays::vectors = s->CDataArrays::vectors;
    CDataArrays::quaternions = s->CDataArrays::quaternions;
    id = s->id;
    effectType = s->effectType;
    durationType = s->durationType;
    duration = s->duration;
    elapsed = s->elapsed;
    animation = s->animation;
    animationPriority = s->animationPriority;
    flags = s->flags;
    creatorId = s->creatorId;
    abilityId = s->abilityId;
    invalid = s->invalid;
    syncState = s->syncState;
    started = s->started;
    engineParams.integers = s->engineParams.integers;
    engineParams.floats = s->engineParams.floats;
    engineParams.flags = s->engineParams.flags;
    engineParams.objects = s->engineParams.objects;
    engineParams.strings = s->engineParams.strings;
    engineParams.vectors = s->engineParams.vectors;
    engineParams.quaternions = s->engineParams.quaternions;
    vfxHandle = s->vfxHandle;
    aoeObjectId = s->aoeObjectId;
    return this;
}
