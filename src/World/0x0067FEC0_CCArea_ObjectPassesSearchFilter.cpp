// Keep SDK bit-test declarations distinct from the VC8 intrinsics.
#include <intrin.h>
#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// This header carries a one-parameter vector view, separate from the STL.
#define std EffectContainers
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#undef std

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

namespace std {
template<class T> class set {
public:
    bool Contains(const T* key);
};
}

class CCCreature { public: char pad0[0xc18]; std::set<unsigned int> perceived; };
class GroupHostility {
public:
    unsigned int IsCreatureHostile(int a, int b);
};

class CClientExoApp {
public:
    char pad0[0x1b0];
    GroupHostility* groupHostility;
};
extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    virtual ~CCObject() {}
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual int vf10();
    int ForScript_IsDead();
    int unk04[4];
    unsigned char objectType;   // +0x14
    char pad0[0x70 - 0x15];
    __declspec(align(4)) char effects[sizeof(SEffectsHolder)]; // +0x70
    char pad1[0xb8 - 0x70 - sizeof(SEffectsHolder)];
    ECBase::ECString str;       // +0xb8
    char pad2[0x3c0 - 0xb8 - sizeof(ECBase::ECString)];
    int group;                  // +0x3c0
};

class CCArea {
public:
    static unsigned int __stdcall ObjectPassesSearchFilter(CCObject* candidate, unsigned int type_mask, ECBase::ECString* tag, int group, CCObject* source, int hostility, int living, int perceived);
};

// FUNCTION: 0x0067FEC0
unsigned int __stdcall CCArea::ObjectPassesSearchFilter(CCObject* candidate, unsigned int type_mask, ECBase::ECString* tag, int group, CCObject* source, int hostility, int living, int perceived)
{
    unsigned int result = 0;
    if (candidate && ((unsigned char)((SEffectsHolder*)candidate->effects)->IsActive() || tag->size()) && (type_mask & (1u << (candidate->objectType - 1)))) {
        result = 1;
        if (tag->size()) { if (!candidate->str.EqualsNoCase(tag)) result = 0; }
        if (result && group != -1 && candidate->group != group) result = 0;
        if (result) {
        if (hostility && source) {
            result = (unsigned int)g_clientExoApp->groupHostility;
            if (!candidate->vf10() || !source->vf10() || !result)
                result = 0;
            else
                result = ((GroupHostility*)result)->IsCreatureHostile(candidate->vf10(), source->vf10());
        }
        if (result && living)
            result = candidate->ForScript_IsDead() == 0;
        if (result && perceived) {
            unsigned int key = ((SmartData::Attribute*)((char*)candidate + 4))->Get();
            int c = source->vf10();
            result = ((CCCreature*)c)->perceived.Contains(&key) ? 1 : 0;
        }
        }
    }
    return result;
}
