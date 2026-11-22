// Candidate for 0x006A62F0 CCCreature::OnAnimEventDeathblowDamage.

// Supplement the missing static helper declared in its matched source.
// This adds no data or virtual slots to the verified class layout.
#define SetCreator(id) SetCreator(id); static void __cdecl SetCreatorFromObjectId(CGameEffect* effect, int creatorId)
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#undef SetCreator
namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class String {
public:
    int WideToLongSigned();
};

class AnimEvent {
public:
    char pad0[0x1c];
    const wchar_t* text;  // +0x1c
};

namespace SmartData {
class Attribute {
public:
    int pad[4];
    unsigned int Get();
};
}

class CCCreature {
public:
    int pad0;                      // +0x00 vptr stand-in
    SmartData::Attribute attr4;    // +0x04
    char pad1[0x70 - 0x14];
    char effects[sizeof(SEffectsHolder)];  // +0x70 abstract base subobject storage
    bool CanBleed();
    void OnAnimEventDeathblowDamage(AnimEvent* event);
};

// FUNCTION: 0x006A62F0
void CCCreature::OnAnimEventDeathblowDamage(AnimEvent* event)
{
    if (!CanBleed())
        return;
    int iVar3 = 0x3f7;
    if (event != 0)
    {
        event = (AnimEvent*)event->text;
        std::wstring s((const wchar_t*)event);
        int r = reinterpret_cast<String*>(&s)->WideToLongSigned();
        if (r != 0)
            iVar3 = r;
    }
    CGameEffect* effect = new CGameEffect(4);
    if (effect != 0)
    {
        effect->durationType = 1;
        effect->SetInteger(0, iVar3);
        *(int*)effect->pad1 = 0;  // duration at +0x2c
        unsigned int id = attr4.Get();
        CGameEffect::SetCreatorFromObjectId(effect, id);
        reinterpret_cast<SEffectsHolder*>(effects)->AddEffect(effect);
    }
}
