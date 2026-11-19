// Candidate for 0x006A62F0 CCCreature::OnAnimEventDeathblowDamage.

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class ScriptBackend {
public:
    int ForScript_StringToInt();
};

class AnimEvent {
public:
    char pad0[0x1c];
    const wchar_t* text;  // +0x1c
};

class CDataArrays {
public:
    void SetInteger(int key, int value);
};

class CGameEffect : public CDataArrays {
public:
    CGameEffect(int kind);
    static void __cdecl SetCreatorFromObjectId(CGameEffect* effect, int creatorId);
    char pad0[0x28];
    int durationType;  // +0x28
    int duration;      // +0x2c
    char pad1[0x7c - 0x30];
};

class SEffectsHolder {
public:
    int AddEffect(void* effect);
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
    SEffectsHolder effects;        // +0x70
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
        int r = reinterpret_cast<ScriptBackend*>(&s)->ForScript_StringToInt();
        if (r != 0)
            iVar3 = r;
    }
    CGameEffect* effect = new CGameEffect(4);
    if (effect != 0)
    {
        effect->durationType = 1;
        effect->SetInteger(0, iVar3);
        effect->duration = 0;
        unsigned int id = attr4.Get();
        CGameEffect::SetCreatorFromObjectId(effect, id);
        effects.AddEffect(effect);
    }
}
