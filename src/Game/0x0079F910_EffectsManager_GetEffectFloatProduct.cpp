extern "C" void __cdecl _invalid_parameter_noinfo();
class EffectList;
class CDataArrays { public: float GetFloat(unsigned int index); };
class CGameEffect { public: char pad0[0x54]; CDataArrays data; };
class EffectMatcher {
public:
    typedef bool (__stdcall *Fn)(CGameEffect*, int);
    static bool __stdcall TypeIs(CGameEffect*, int);
    static bool __stdcall InvalidWordIs(CGameEffect*, int);
    static bool __stdcall IdIs(CGameEffect*, int);
    Fn fn;
    int value;
    bool flag;
};
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    T& operator[](unsigned i) { if (!(i < (first == 0 ? 0 : (unsigned)(last-first)))) _invalid_parameter_noinfo(); return first[i]; }
    static T s_default;
    T* AtPtr(unsigned i) { if (i < (first == 0 ? 0 : (unsigned)(last-first))) return &(*this)[i]; return &s_default; }
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}
class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(EffectMatcher::Fn fn, int type, bool zero);
    void PushBack(EffectMatcher* p);
};
class EffectHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual EffectList* vf08();
};
class EffectList {
public:
    void CollectEffectsMatchingPattern(std::vector<CGameEffect*>* out, EffectMatcherVector* pattern);
};
class EffectsManager {
public:
    static float __stdcall GetEffectFloatProduct(EffectHolder* holder, int type, float initial, int excludedId);
};
// FUNCTION: 0x0079F910
float __stdcall EffectsManager::GetEffectFloatProduct(EffectHolder* holder, int type, float initial, int excludedId)
{
    EffectList* list = holder->vf08();
    if (list != 0) {
        EffectMatcher p;
        std::vector<CGameEffect*> found(0);
        EffectMatcherVector filters(EffectMatcher::TypeIs, type, false);
        p.fn = EffectMatcher::InvalidWordIs;
        p.value = 0;
        p.flag = false;
        filters.PushBack(&p);
        if (excludedId != -1) {
            p.fn = EffectMatcher::IdIs;
            p.value = excludedId;
            p.flag = true;
            filters.PushBack(&p);
        }
        list->CollectEffectsMatchingPattern(&found, &filters);
        unsigned int i = 0;
        while (i < (found.first == 0 ? 0 : (unsigned int)(found.last - found.first))) {
            CGameEffect* effect = *found.AtPtr(i);
            initial = effect->data.GetFloat(1) * initial;
            ++i;
        }
    }
    return initial;
}

