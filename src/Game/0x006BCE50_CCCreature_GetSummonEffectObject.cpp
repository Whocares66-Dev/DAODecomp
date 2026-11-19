// Candidate for 0x006BCE50 CCCreature::GetSummonEffectObject.

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

class CDataArrays {
public:
    int GetObject(unsigned int index);
};

class EffectList;
class CGameEffect;

namespace ECBase {
template<class T> class ECDynArray {
public:
    static void* s_default;
};
}

class EffectsHolderIface {
public:
    virtual void vf00();
    virtual EffectList* vf04();
};

class Stub {
public:
    unsigned char GetByte_0xC();
};

struct EffectMatcher {
    void* typeIs;
    int type;
    unsigned char flag;
    static int TypeIs(void* effect);
};

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(unsigned int count);
    void PushBack(EffectMatcher* m);
};

class EffectList {
public:
    void CollectEffectsMatchingPattern(void* out, void* pattern);
};

class CCCreature {
public:
    char pad0[0x70];
    EffectsHolderIface effects;
    char pad1[0x604 - 0x70 - 4];
    Stub isSummonedCreature;
    int GetSummonEffectObject();
};

// FUNCTION: 0x006BCE50
int CCCreature::GetSummonEffectObject()
{
    int result = -1;
    if (isSummonedCreature.GetByte_0xC() != 0)
    {
        EffectMatcherVector matchers(0);
        EffectMatcher m;
        m.typeIs = (void*)EffectMatcher::TypeIs;
        m.type = 0x3f1;
        m.flag = 0;
        matchers.PushBack(&m);
        std::vector<void*> found(0);
        EffectList* list = effects.vf04();
        if (list != 0)
        {
            list->CollectEffectsMatchingPattern(&found, &matchers);
        }
        int count = found.first == 0 ? 0 : (int)(found.last - found.first);
        if (count == 1)
        {
            void** p = ((unsigned int)(found.last - found.first) > 0u) ? found.first : (void**)&ECBase::ECDynArray<CGameEffect*>::s_default;
            result = ((CDataArrays*)*p)->GetObject(0);
        }
    }
    return result;
}
