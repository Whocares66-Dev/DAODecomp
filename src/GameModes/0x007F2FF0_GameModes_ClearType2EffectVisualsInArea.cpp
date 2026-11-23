// Candidate for 0x007F2FF0 GameModes::ClearType2EffectVisualsInArea. Check: python tools/daocheck.py <this file>

#include "EffectMatcherVector.h"
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
// The verified vector primary template does not expose this specialization's size method.
namespace std {
template<> class vector<unsigned int> {
public:
    vector(unsigned int);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    int unk00;
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    unsigned int size();
};
}

template<> __forceinline std::vector<void*>::vector(unsigned int) {}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline unsigned Size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& ElementAt(unsigned n) {
        if (!(n < Size())) _invalid_parameter_noinfo();
        return *(first+n);
    }
    __forceinline T& operator[](unsigned i) {
        if (first != 0) {
            if (i < Size()) return ElementAt(i);
        }
        return s_default;
    }
};
}

// Initialize storage before beginning base cleanup protection, then append the matcher.
__forceinline EffectMatcherVector::EffectMatcherVector(EffectMatcher::Fn fn, int kind, bool flag)
    : std::vector<void*>((this->EffectMatcherVector::EffectMatcherVector(0), 0)) {
    EffectMatcher m;
    m.fn = (void*)fn;
    m.arg = kind;
    m.flag = flag;
    PushBack(m);
}

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual bool vf94();
    int pad0[27];
    char effects[sizeof(SEffectsHolder)];
};

class CCArea {
public:
    int pad0[0x690 / 4];
    ECBase::ECDynArray<unsigned int> objectIds;
};

class CCModule {
public:
    CCArea* CurrentArea();
};

class CClientExoApp {
public:
    CCModule* GetModule();
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class GameModes {
public:
    static void __cdecl ClearType2EffectVisualsInArea();
};

// FUNCTION: 0x007F2FF0
void __cdecl GameModes::ClearType2EffectVisualsInArea()
{
    CCArea* first = g_clientExoApp->GetModule()->CurrentArea();
    if (first != 0) {
        CCArea* area = g_clientExoApp->GetModule()->CurrentArea();
        unsigned int i = 0;
        ECBase::ECDynArray<unsigned int>& ids = area->objectIds;
        if (ids.size() > 0) {
            do {
                CCObject* obj = g_clientExoApp->GetObjectById(ids[i]);
                if (obj != 0 && obj->vf94()) {
                    EffectMatcherVector vec((EffectMatcher::Fn)&EffectMatcher::TypeIs, 2, false);
                    ((SEffectsHolder*)obj->effects)->StopEffectVisualsMatching(&vec);
                }
                ++i;
            } while (i < ids.size());
        }
    }
}
