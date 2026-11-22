// Candidate for 0x00631710 CCParty::UpdateInactivePortraits.

#include <yvals.h>
#include <stdlib.h>
#include <crtdbg.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* cap;
    __forceinline unsigned int size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned int i) {
        _SCL_SECURE_VALIDATE_RANGE(i < size());
        return *(first + i);
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& At(unsigned int i) {
        if (i < size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

class Stub {
public:
    ECBase::ECDynArray<unsigned int>* GetAddress_0xC();
};

class Core {
public:
    int pad0[4];
    template<class T> bool VectorContains(T* value);
};

class CCCreature {
public:
    bool UpdatePortrait();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCParty {
public:
    int pad0[0x234 / 4];
    Core activePartyIds;
    Stub poolMembers;
    int GetPartyPoolCount();
    void UpdateInactivePortraits();
};

// FUNCTION: 0x00631710
void CCParty::UpdateInactivePortraits()
{
    int count = GetPartyPoolCount();
    unsigned int i = 0;
    if (count > 0) {
        ECBase::ECDynArray<unsigned int>* rep = poolMembers.GetAddress_0xC();
        Core* active = &activePartyIds;
        do {
            unsigned int id = rep->At(i);
            unsigned int local = id;
            if (!active->VectorContains(&local)) {
                CCCreature* c = g_clientExoApp->GetCreatureById(id);
                if (c != 0) {
                    c->UpdatePortrait();
                }
            }
            i = i + 1;
        } while ((int)i < count);
    }
}



