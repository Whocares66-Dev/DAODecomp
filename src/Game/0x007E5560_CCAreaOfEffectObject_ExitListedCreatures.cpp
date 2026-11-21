#include "CGameObject.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    int padC;
    unsigned int size();
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    unsigned int Size() const { return this->first == 0 ? 0 : (unsigned int)(this->last - this->first); }
    T& operator[](unsigned int n) {
        if (!(n < Size())) _invalid_parameter_noinfo();
        return *(this->first + n);
    }
    T& At(unsigned int n) {
        if (n < Size())
            return (*this)[n];
        return s_default;
    }
};
}

class CCCreature : public CGameObject {
public:
    char pad18[0x120 - 0x18];
    int position[4];
    char pad130[0xba8 - 0x130];
    ECBase::ECDynArray<unsigned int> triggerSet;
};


class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    char pad[0x680];
    ECBase::ECDynArray<unsigned int> creatures;
};

class CCObject : public CGameObject {
public:
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual CCArea* GetArea();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void* otherObject, unsigned char runNow);
    virtual int ContainsPoint(void* point);
    char pad18[0x440 - 0x18];
};

class CCAreaOfEffectObject : public CCObject {
public:
    char pad440[0x4ac - 0x440];
    unsigned int creatorId;
    char pad4B0[0x4d4 - 0x4b0];
    int abilityId;
    void ExitListedCreatures(int unused);
};

class Core {
public:
    int pad0;
    unsigned int* begin;
    unsigned int* end;
    template<class T> bool VectorContains(const T& value);
    template<class T> void VectorRemoveValue(T value);
};

template<class T, class A, class B, class C> __declspec(noinline) int SmartData::Attribute<T,A,B,C>::Get() { return pad[2]; }
// FUNCTION: 0x007E5560
void CCAreaOfEffectObject::ExitListedCreatures(int unused)
{
    ECBase::ECDynArray<unsigned int>& list = GetArea()->creatures;
    for (unsigned int i = 0; i < list.size(); ++i) {
        CCCreature* creature = g_clientExoApp->GetCreatureById(list.At(i));
        if (creature != 0 && ContainsPoint(&creature->position) != 0) {
            if (((Core*)&creature->triggerSet)->VectorContains<unsigned int>(CGameObject_data.Get())) {
                unsigned int key = CGameObject_data.Get();
                ((Core*)&creature->triggerSet)->VectorRemoveValue<void*>(&key);
                CCObject::RaiseEnterOrExitEvent(0, creatorId, creature->CGameObject_data.Get(), (void*)abilityId, 1);
            }
        }
    }
}
