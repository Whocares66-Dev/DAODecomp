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
template<class T> struct StackReference { const T& value; __forceinline StackReference(const T& v) : value(v) {} };
namespace Core { template<class T> bool __fastcall VectorContains(const std::vector<T>& values, StackReference<T> key); }
namespace SmartData { template<class T> class Attribute { public: T* GetAddress_0xC(); int pad[7]; }; }
class CCCreature { public: bool ReleasePortrait(); };
class CClientExoApp { public: CCCreature* GetCreatureById(unsigned int); };
extern CClientExoApp* g_clientExoApp;
class CCParty {
public:
    int pad0[0x234/4];
    ECBase::ECDynArray<unsigned int> activePartyIds;
    SmartData::Attribute<ECBase::ECDynArray<unsigned int> > poolMembers;
    int GetPartyPoolCount();
    void ReleaseInactivePortraits();
};
// FUNCTION: 0x006317A0
void CCParty::ReleaseInactivePortraits() {
    int count = GetPartyPoolCount();
    unsigned int i = 0;
    if (count > 0) {
        ECBase::ECDynArray<unsigned int>* rep = poolMembers.GetAddress_0xC();
        ECBase::ECDynArray<unsigned int>* active = &activePartyIds;
        do {
            unsigned int id = rep->At(i);
            unsigned int local = id;
            if (!Core::VectorContains(*active, StackReference<unsigned int>(local))) {
                CCCreature* c = g_clientExoApp->GetCreatureById(id);
                if (c != 0) {
                    c->ReleasePortrait();
                }
            }
            i = i + 1;
        } while ((int)i < count);
    }
}
