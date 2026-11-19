// Candidate for 0x006B90E0 CCCreature::HasPoisonEffect.

namespace std {
template<class T>
struct vector {
    int unk00;
    T* first;
    T* last;
    T* end;
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class EffectsHolder {
public:
    void CollectMatchingEffects(void* outEffects, int type, int creator, int field44, int effectId, int durationType);
};

class CCCreature {
public:
    int pad0[0x70 / 4];
    EffectsHolder effects;  // 0x070
    bool HasPoisonEffect();
};

// FUNCTION: 0x006B90E0
bool CCCreature::HasPoisonEffect()
{
    std::vector<void*> list(0);
    effects.CollectMatchingEffects(&list, 0x401, -1, 0, -1, 0);
    unsigned int n;
    if (list.first == 0)
        n = 0;
    else
        n = (int)((char*)list.last - (char*)list.first) >> 2;
    return n >= 1;
}
