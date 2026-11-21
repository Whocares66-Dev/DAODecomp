extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    __forceinline unsigned size() const { return begin == 0 ? 0 : (unsigned)(end - begin); }
    __forceinline T& operator[](unsigned n) { if (!(n < size())) _invalid_parameter_noinfo(); return begin[n]; }
    int unk00;
    T* begin;
    T* end;
    T* cap;
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned count) : std::vector<T>(count) {}
    void* operator=(void* other);
    __forceinline T& operator[](unsigned n) { if (n < size()) return std::vector<T>::operator[](n); return s_default; }
    static T s_default;
};
template<class T> T ECDynArray<T>::s_default;
}

class CCCreature {
public:
    int pad0[0xb0c/4];
    float speedOffset;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CCParty;

class PartyFollow {
public:
    static void __stdcall ResetCatchUp(CCParty* party);
};

// FUNCTION: 0x00760C60
void __stdcall PartyFollow::ResetCatchUp(CCParty* party)
{
    ECBase::ECDynArray<unsigned int> a(0);
    a = (void*)((char*)party + 0x234);
    ECBase::ECDynArray<unsigned int> b(0);
    b = (void*)((char*)party + 0x260);

    unsigned n = a.size();
    unsigned total = n + b.size();
    for (unsigned i = 0; i < total; ++i) {
        CCCreature* c;
        if (i < n) c = g_clientExoApp->GetCreatureById(a[i]);
        else c = g_clientExoApp->GetCreatureById(b[i-n]);
        if (c) c->speedOffset = 0.0f;
    }
}
