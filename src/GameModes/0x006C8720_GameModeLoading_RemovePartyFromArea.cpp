
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
#include <windows.h>

namespace std {
template<class T> class vector {
public:
    vector(void* source);
    void _Tidy() throw();
    int pad0;
    T* first;
    T* last;
    T* end;
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<void*> {
public:
    ECDynArray(void* source);
    static T s_default;
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class CCCreature {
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
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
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
    virtual void RemoveFromArea();
};

class CCParty {
public:
    char pad0[0x244];
    Stub poolMembers;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class GameModeLoading {
public:
    void RemovePartyFromArea();
};

// FUNCTION: 0x006C8720
void GameModeLoading::RemovePartyFromArea()
{
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        ECBase::ECDynArray<unsigned int> ids(party->poolMembers.GetAddress_0xC());
        unsigned int n;
        if (ids.first == 0) {
            n = 0;
        } else {
            n = (unsigned int)(((int)ids.last - (int)ids.first) >> 2);
        }
        unsigned int i = 0;
        if (n > 0) {
            do {
                void** p = (ids.first != 0 && i < (unsigned int)(ids.last - ids.first))
                    ? ids.first + i
                    : (void**)&ECBase::ECDynArray<unsigned int>::s_default;
                CCCreature* c = g_clientExoApp->GetCreatureById((unsigned int)*p);
                if (c != 0) {
                    c->RemoveFromArea();
                }
                i = i + 1;
            } while (i < n);
        }
    }
}

