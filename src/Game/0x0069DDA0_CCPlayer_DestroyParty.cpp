
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// Candidate for 0x0069DDA0 CCPlayer::DestroyParty.

namespace std {
template<class T> class vector {
public:
    vector(void* source);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(void* source);
    static T s_default;
    __forceinline unsigned int Size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned int i) { if (!(i < Size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T* At(unsigned int i) { if (i < Size()) return &(*this)[i]; return &s_default; }
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class CCParty;

class CCCreature {
public:
    virtual ~CCCreature();
    char pad4[0xb98 - 4];
    ECBase::ECDynArray<unsigned int> ownedAreasOfEffect;
};

class CCAreaOfEffectObject {
public:
    virtual ~CCAreaOfEffectObject();
};

class CCParty {
public:
    virtual ~CCParty();
    char pad0[0x244 - 4];
    Stub poolMembers;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
    CCAreaOfEffectObject* GetAreaOfEffectObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* party;
    void DestroyParty();
};

// FUNCTION: 0x0069DDA0
void CCPlayer::DestroyParty()
{
    CCParty* p = g_clientExoApp->GetParty();
    if (p != 0) {
        ECBase::ECDynArray<unsigned int> ids(p->poolMembers.GetAddress_0xC());
        unsigned int count;
        if (ids.first == 0) {
            count = 0;
        } else {
            count = (int)((char*)ids.last - (char*)ids.first) >> 2;
        }
        unsigned int i = 0;
        if (count > 0) {
            do {
                unsigned int* idp;
                unsigned int* f = ids.first;
                if (f != 0 && i < (unsigned int)(((char*)ids.last - (char*)f) >> 2)) {
                    idp = f + i;
                } else {
                    idp = &ECBase::ECDynArray<unsigned int>::s_default;
                }
                CCCreature* c = g_clientExoApp->GetCreatureById(*idp);
                if (c != 0) {
                    unsigned int n = c->ownedAreasOfEffect.Size();
                    unsigned int j = 0;
                    while (j < n) {
                        unsigned int* aidp = c->ownedAreasOfEffect.At(j);
                        CCAreaOfEffectObject* a = g_clientExoApp->GetAreaOfEffectObjectById(*aidp);
                        if (a != 0) {
                            delete a;
                        }
                        ++j;
                    }
                    delete c;
                }
                ++i;
            } while (i < count);
        }
    }
    CCParty* pp = party;
    if (pp != 0) {
        delete pp;
    }
    party = 0;
}

