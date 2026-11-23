#include "EffectVectorStorage.h"
template<> std::vector<unsigned int>::vector(size_type);
template<> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
// Supplement the missing static predicate without changing the header layout.
#define AbilityIs() AbilityIs(); static bool __stdcall CreatorIs(void*, int)
#include "EffectMatcherVector.h"
#include "EffectsHolder.h"
#undef AbilityIs

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray : public EffectVectorStorage<T> {
public:
    static T s_default;
    __forceinline unsigned count() const { return this->_Myfirst == 0 ? 0 : (unsigned)(this->_Mylast-this->_Myfirst); }
    __forceinline T* Data() const { return this->_Myfirst; }
    T& CheckedAt(unsigned i) {
        if (!(i < count())) _invalid_parameter_noinfo();
        return ((T*)Data())[i];
    }
    T* At(unsigned i) {
        if (i < this->count()) return &CheckedAt(i);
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
        EffectVectorStorage<unsigned int>* areaVec = 0;
        unsigned area;
        area = g_clientExoApp->GetAreaById(obj->areaId);
        if (area) areaVec = (EffectVectorStorage<unsigned int>*)(area + 0x690);
        unsigned i = 0;
        if (areaVec->size() > i) {
            do {
                unsigned* elem=((ECBase::ECDynArray<unsigned>*)areaVec)->At(i);
                CCObject* o2 = g_clientExoApp->GetObjectById(*elem);
                if (o2 != 0) {
                    EffectMatcherVector matchers((EffectMatcher::Fn)EffectMatcher::CreatorIs, creator, false);

                    if (ability != 0) {
                        EffectMatchRule arg = {(void*)EffectMatcher::AbilityIs, ability, false};
                        matchers.PushBack((const EffectMatcher&)arg);
                    }
                    ((EffectsHolder*)((char*)o2 + 0x70))->RemoveMatchingEffects(&matchers, false);
                }
                ++i;
            } while (i < areaVec->size());
        }
    }
    return 0;
}


