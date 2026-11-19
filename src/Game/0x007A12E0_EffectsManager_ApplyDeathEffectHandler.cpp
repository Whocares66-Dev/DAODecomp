#include <windows.h>

class ScriptBackend;
struct EffectMatcher {
    void* fn;
    int a;
    unsigned char b;
    static void DurationTypeIs();
    static void TypeIs();
    static void InvalidWordIs();
};

class ScriptBackend {
public:
    void MakeEffectFilter(void* fn, int a, int b);
};

namespace std {
template<class T> class vector {
public:
    vector() { ((ScriptBackend*)this)->MakeEffectFilter((void*)EffectMatcher::DurationTypeIs, 5, 0); }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

class CDataArrays {
public:
    int GetInteger(unsigned int index);
    void SetInteger(int index, int value);
};

class GdaTables {
public:
    static int __cdecl GetDeathAnimation(unsigned int row, bool unsync, int castColumn);
};

class EffectMatcherVector {
public:
    void PushBack(void* m);
    int pad[4];
};

class EffectHolderBase {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void Apply(void* effect);
};

class EffectsManager {
public:
    int ApplyDeathEffectHandler(void* holder, void* effect);
    void RaiseApplyEffect(void* holder, void* effect);
    void ForEachMatchingEffect(void* holder, void* filter, void* callback);
    static int __stdcall RemoveEffectKeep(void* holder, void* effect);
};

// FUNCTION: 0x007A12E0
int EffectsManager::ApplyDeathEffectHandler(void* holder, void* effect)
{
    if (effect == 0) {
        return 1;
    }
    int* ef = (int*)effect;
    ef[0x28 / 4] = 6;
    ef[0x38 / 4] = 0x3e7;
    CDataArrays* arr = (CDataArrays*)effect;
    unsigned int row = arr->GetInteger(0);
    int iVar2 = arr->GetInteger(1);
    bool bl = (iVar2 == 0);
    ef[0x34 / 4] = GdaTables::GetDeathAnimation(row, bl, 0);
    if (bl) {
        ((CDataArrays*)((char*)effect + 0x54))->SetInteger(3, 1);
    }
    RaiseApplyEffect(holder, effect);
    if (ef[0x48 / 4] != 0) {
        return 1;
    }
    std::vector<void*> filter;
    EffectMatcher m;
    m.fn = (void*)EffectMatcher::TypeIs;
    m.a = 4;
    m.b = 0;
    ((EffectMatcherVector*)&filter)->PushBack(&m);
    m.fn = (void*)EffectMatcher::InvalidWordIs;
    m.a = 0;
    m.b = 0;
    ((EffectMatcherVector*)&filter)->PushBack(&m);
    ForEachMatchingEffect(holder, &filter, (void*)EffectsManager::RemoveEffectKeep);
    ((EffectHolderBase*)holder)->Apply(effect);
    return 0;
}
