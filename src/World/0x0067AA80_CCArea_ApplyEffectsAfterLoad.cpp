#include <windows.h>
#include <string.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

#pragma pack(push, 1)
namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring(char* text);
    ~wstring();
};
}

class ResRef {
public:
    int w[16];
    char tail;
    char* ToCString();
};

struct LocalRes {
    char a;
    char b;
    char c;
    ResRef ref;
};
#pragma pack(pop)



class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
    virtual void vf04();
    virtual void vf08();
    virtual int GetDefaultEffectFlags();
    virtual void UpdateEffects();
    virtual void ApplyAllEffects(unsigned char param_1);
};

class CCArea : public CGameObject {
public:
    char pad0[0x7C];
    unsigned int pad80[0x10];
    char pad1[0xC];
    char effectsHolderArea[4];
    int ApplyEffectsAfterLoad();
};

// FUNCTION: 0x0067AA80
int CCArea::ApplyEffectsAfterLoad()
{
    LocalRes local;
    memcpy(&local.ref, (char*)this + 0x80, 0x41);
    std::wstring name(local.ref.ToCString());
    ((SEffectsHolder*)((char*)this + 0xCC))->ApplyAllEffects(0);
    ((CGameObject*)this)->vf64();
    return 1;
}
