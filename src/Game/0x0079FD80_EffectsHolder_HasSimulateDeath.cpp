#include <windows.h>

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    bool empty();
    int pad[4];
};
}

class EffectMatcher {
public:
    static void TypeIs();
    static void EngineFlagIs();
    static void InvalidWordIs();
    void* fn;
    int arg;
    bool flag;
};

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(unsigned int count);
    void PushBack(EffectMatcher* m);
    __forceinline void PushBackMatcher(void* f, int a, bool b)
    {
        EffectMatcher m;
        m.fn = f;
        m.arg = a;
        m.flag = b;
        PushBack(&m);
    }
};

class MatcherPattern : public EffectMatcherVector {
public:
    __forceinline MatcherPattern(EffectMatcher& m, void* f, int a, bool b) : EffectMatcherVector(0)
    {
        m.fn = f;
        m.arg = a;
        m.flag = b;
        PushBack(&m);
    }
};

class EffectList {
public:
    void CollectEffectsMatchingPattern(void* a, void* b);
};

class EffectsHolder {
public:
    virtual ~EffectsHolder();
    virtual EffectList* vf04();
    virtual void vf08();
    virtual int GetDefaultEffectFlags();
    bool HasSimulateDeath(bool param_1);
};

// FUNCTION: 0x0079FD80
bool EffectsHolder::HasSimulateDeath(bool param_1)
{
    EffectMatcher t;
    MatcherPattern matchers(t, (void*)&EffectMatcher::TypeIs, 0x415, false);
    if (param_1) {
        t.fn = (void*)&EffectMatcher::EngineFlagIs;
        t.arg = 4;
        t.flag = false;
        matchers.PushBack(&t);
    }
    t.fn = (void*)&EffectMatcher::InvalidWordIs;
    t.arg = 0;
    t.flag = false;
    matchers.PushBack(&t);
    EffectList* list = vf04();
    std::vector<void*> result(0);
    list->CollectEffectsMatchingPattern(&result, &matchers);
    bool empty = result.empty();
    return !empty;
}
