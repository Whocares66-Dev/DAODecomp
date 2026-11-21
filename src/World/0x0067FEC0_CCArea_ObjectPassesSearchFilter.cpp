#include <windows.h>

namespace ECBase {
class ECString {
public:
    int pad0[5];
    int length;   // +0x14
    bool EqualsNoCase(ECString* other);
};
}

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

class SEffectsHolder {
public:
    virtual ~SEffectsHolder() {}
    virtual void s04();
    virtual void s08();
    virtual void s0C();
    virtual void s10();
    virtual void s14();
    virtual void s18();
    virtual void s1C();
    virtual void s20();
    virtual void s24();
    virtual void s28();
    virtual void s2C();
    virtual void s30();
    virtual void s34();
    virtual void s38();
    virtual void s3C();
    virtual void s40();
    virtual void s44();
    virtual void s48();
    virtual void s4C();
    virtual void s50();
    virtual void s54();
    virtual void s58();
    virtual void s5C();
    virtual void s60();
    virtual void s64();
    virtual void s68();
    virtual bool vf6C();
};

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
    SEffectsHolder effects;          // +0x70
    char pad1[0xb8 - 0x74];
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
    if (candidate && (candidate->effects.vf6C() || tag->length) && (type_mask & (1u << (candidate->objectType - 1)))) {
        result = 1;
        if (tag->length) { if (!candidate->str.EqualsNoCase(tag)) result = 0; }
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
