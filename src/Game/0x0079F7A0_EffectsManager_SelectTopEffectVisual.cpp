extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    vector() {}
    ~vector() { _Tidy(); }
    void _Tidy() throw();
    int unk0;
    __forceinline unsigned int size() const {
        return first == 0 ? 0 : last - first;
    }
    __forceinline T& operator[](unsigned int i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    static T s_default;
    __forceinline T* AtPtr(unsigned i) {
        T* base = first;
        if (base == 0)
            return &s_default;
        if (size() <= i)
            return &s_default;
        return &(*this)[i];
    }
    T* first;
    T* last;
    T* end;
};
}

class EffectList;
class CDataArrays {
public:
    int GetInteger(unsigned int index);
};
class CGameEffect {
public:
    int pad0[8];
    int effectId;
    int pad24[12];
    CDataArrays data;
    int pad58[7];
    unsigned int visualHandle;
};

struct EffectMatcher {
    typedef bool (__stdcall *Fn)(CGameEffect*, int);
    __forceinline EffectMatcher(Fn fn, int value, bool flag) : fn(fn), value(value), flag(flag) {}
    Fn fn;
    int value;
    bool flag;
    static bool __stdcall VfxIs(CGameEffect*, int);
    static bool __stdcall InvalidWordIs(CGameEffect*, int);
    static bool __stdcall IdIs(CGameEffect*, int);
};

class EffectMatcherVector {
public:
    EffectMatcherVector(EffectMatcher::Fn fn, int value, bool flag);
    ~EffectMatcherVector() {}
    void PushBack(const EffectMatcher& matcher);
    std::vector<void*> data;
};

class EffectList {
public:
    void CollectEffectsMatchingPattern(std::vector<CGameEffect*>* out, EffectMatcherVector* pattern);
};

class CCVisualEffect {
public:
    static int GetRowPriority(unsigned int rowId);
};

class VfxManager {
public:
    static VfxManager* Get();
    void ApplyRemoteMaterial(unsigned int effectHandle);
};

class EffectHolder {
public:
    virtual void* vf0();
    virtual void* vf4();
    virtual EffectList* GetEffectList();
};

class EffectsManager {
public:
    void SelectTopEffectVisual(EffectHolder* holder, CGameEffect* effect, bool flag);
};

// FUNCTION: 0x0079F7A0
void EffectsManager::SelectTopEffectVisual(EffectHolder* holder, CGameEffect* effect, bool flag)
{
    EffectList* list = holder->GetEffectList();

    if (list != 0) {
        std::vector<CGameEffect*> matches(0);
        CGameEffect* found;
        EffectMatcherVector filter(EffectMatcher::VfxIs, 0, true);
        filter.PushBack(EffectMatcher(EffectMatcher::InvalidWordIs, 0, false));
        if (effect && !flag) {
            filter.PushBack(EffectMatcher(EffectMatcher::IdIs, effect->effectId, true));
        }
        list->CollectEffectsMatchingPattern(&matches, &filter);

        found = 0;
        int best = 0;
        if (effect && flag) {
            best = CCVisualEffect::GetRowPriority(effect->data.GetInteger(2));
        }

        for (unsigned int i = 0; i < matches.size(); ++i) {
            CGameEffect* row = *matches.AtPtr(i);
            if (row != 0) {
                int pri = CCVisualEffect::GetRowPriority(row->data.GetInteger(2));
                if (pri > best) {
                    found = row;
                    best = pri;
                }
            }
        }

        if (found != 0) {
            VfxManager::Get()->ApplyRemoteMaterial(found->visualHandle);
        }
    }
}