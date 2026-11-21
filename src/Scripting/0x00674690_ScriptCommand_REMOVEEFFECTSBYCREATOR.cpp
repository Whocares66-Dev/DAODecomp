#include <windows.h>

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    int size();
    __forceinline unsigned count() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T* Data() const { return first; }
    T& operator[](unsigned i) {
        if (!(i < count())) _invalid_parameter_noinfo();
        return ((T*)Data())[i];
    }
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T* At(unsigned i) {
        if (i < this->count()) return &std::vector<T>::operator[](i);
        return &s_default;
    }
};
}

class CVirtualMachine {
public:
    int StackPopObject(unsigned* out);
    int StackPopInteger(int* out);
};
extern CVirtualMachine* g_pVirtualMachine;

class EffectMatcher {
public:
    typedef bool (__stdcall *Fn)(void*,int);
    static bool __stdcall CreatorIs(void*,int);
    static bool __stdcall AbilityIs(void*,int);
    Fn fn;
    int value;
    bool flag;
};

class EffectsHolder {
public:
    void RemoveMatchingEffects(void* matchers, bool includeProtected);
};

class EffectMatcherVector : public std::vector<void*> {
public:
    int unkC;
    EffectMatcherVector(EffectMatcher::Fn fn, int creator, bool flag);
    void PushBack(const EffectMatcher& arg);
};

class CCObject {
public:
    char pad0[0x254];
    unsigned areaId;
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
    unsigned GetAreaById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int REMOVEEFFECTSBYCREATOR(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00674690
int ScriptCommand::REMOVEEFFECTSBYCREATOR(int, int)
{
    unsigned creator;
    int ability;
    if (g_pVirtualMachine->StackPopObject(&creator) == 0)
        return -639;
    ability = 0;
    if (g_pVirtualMachine->StackPopInteger(&ability) == 0)
        return -639;
    CCObject* obj = g_clientExoApp->GetObjectById(creator);
    if (obj != 0) {
        std::vector<unsigned int>* areaVec = 0;
        unsigned area;
        area = g_clientExoApp->GetAreaById(obj->areaId);
        if (area) areaVec = (std::vector<unsigned int>*)(area + 0x690);
        unsigned i = 0;
        if (areaVec->size() > i) {
            do {
                unsigned* elem=((ECBase::ECDynArray<unsigned>*)areaVec)->At(i);
                CCObject* o2 = g_clientExoApp->GetObjectById(*elem);
                if (o2 != 0) {
                    EffectMatcherVector matchers(EffectMatcher::CreatorIs, creator, false);

                    if (ability != 0) {
                        EffectMatcher arg = {EffectMatcher::AbilityIs, ability, false};
                        matchers.PushBack(arg);
                    }
                    ((EffectsHolder*)((char*)o2 + 0x70))->RemoveMatchingEffects(&matchers, false);
                }
                ++i;
            } while (i < areaVec->size());
        }
    }
    return 0;
}


