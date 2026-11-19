// Candidate for 0x006B9050 CCCreature::HasParalyzeEffect.

namespace std {
template <class T>
struct vector {
    int unk00;
    T* first;
    T* last;
    T* end;
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
}

class EffectsHolder {
public:
    virtual ~EffectsHolder();
    virtual void vf04();
    virtual void vf08();
    virtual int GetDefaultEffectFlags();
    void CollectMatchingEffects(void* outEffects, int type, int creator, int field44, int effectId, int durationType);
};

class CCCreature {
public:
    int pad0[0x70 / 4];
    EffectsHolder effects;   // 0x70
    bool HasParalyzeEffect();
};

// FUNCTION: 0x006B9050
bool CCCreature::HasParalyzeEffect()
{
    std::vector<void*> effectList(0);
    effects.CollectMatchingEffects(&effectList, 8, -1, 0, -1, 0);
    int count;
    if (effectList.first == 0)
        count = 0;
    else
        count = ((char*)effectList.last - (char*)effectList.first) >> 2;
    return (unsigned int)count >= 1;
}
