#include "ResRef.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
#include <intrin.h>
namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring();
    ~wstring();
};

template<class T>
class vector {
public:
    int pad0;
    T* first;
    T* last;
    int size();
    __forceinline unsigned count() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& element(unsigned n) { if (!(n < count())) _invalid_parameter_noinfo(); return first[n]; }
};
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    static T s_default;
};
}

template<class T>
class StringMap {
public:
    T* FindOrDefault(const std::wstring& key);
};



class CreaturePoolRef {
public:
    void SetAvailable(unsigned char available);
    unsigned char GetAvailable();
};

namespace Math { struct Vector4f { float x,y,z,w; }; }
class CCObject {
public:
    void SetPosition(const Math::Vector4f* position, bool force);
};

class CCCreature : public CCObject {
public:
    int pad0[0xb60 / 4];
    CreaturePoolRef creaturePoolRef;
    void ResetPooledCreature();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    int pad0[0x1d0 / 4];
    StringMap<std::vector<unsigned int>*> creaturePool;
    void* CreateObjectFromTemplate(int type, ResRef* templateRef, const Math::Vector4f* position);
    void* CreateObject(int type, ResRef* templateRef, const Math::Vector4f* position);
};

// FUNCTION: 0x00687830
void* CCArea::CreateObject(int type, ResRef* templateRef, const Math::Vector4f* position)
{
    unsigned int i = 0;
    const Math::Vector4f* pos = position;
    std::wstring name;
    void* result = 0;
    templateRef->ToString(&name);
    std::vector<unsigned int>* vec = *(std::vector<unsigned int>**)creaturePool.FindOrDefault(name);
    if (vec != 0) {
        i = 0;
        if (i < (unsigned int)vec->size()) {
            do {
                unsigned int* p;
                if (i < vec->count()) { p = &vec->element(i); } else p = &ECBase::ECDynArray<unsigned int>::s_default;
                CCCreature* c = (CCCreature*)g_clientExoApp->GetCreatureById(*p);
                if (c != 0 && c->creaturePoolRef.GetAvailable() != 0) {
                    c->creaturePoolRef.SetAvailable(0);
                    c->ResetPooledCreature();
                    c->SetPosition(pos, false);
                    result = c;
                    break;
                }
                i = i + 1;
            } while (i < (unsigned int)vec->size());
        }
    } else {
        result = CreateObjectFromTemplate(type, templateRef, pos);
    }
    return result;
}
