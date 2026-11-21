// Candidate for 0x006AAAA0 CCCreature::BuildFootDownSoundKey.

namespace std {
class wstring {
public:
    wchar_t buf[14];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    int Find(const wchar_t* s, unsigned start);
};
}

class Creature;
class Audio {
public:
    static unsigned char __cdecl ShouldPlayMovementSound(Creature* creature);
};

class CAppearance {
public:
    char pad0[0x58];
    unsigned short appearanceType;  // 0x58
};

class CCCreature {
public:
    char pad0[0x7B0];
    CAppearance* appearance;        // 0x7B0
    char pad1[0x950 - 0x7B4];
    int unk950;                   // 0x950
    float unk954;                 // 0x954
    unsigned char unk958;         // 0x958
    char pad2[0xB20 - 0x959];
    int movementState;              // 0xB20

    unsigned int GetSurfaceSoundRow();
    bool IsControlled();
    bool BuildFootDownSoundKey(void* event, void* key);
    unsigned short GetAppearanceType() { return appearance->appearanceType; }
};

// FUNCTION: 0x006AAAA0
bool CCCreature::BuildFootDownSoundKey(void* event, void* key)
{
    if (!Audio::ShouldPlayMovementSound((Creature*)this) ||
        (IsControlled() && GetAppearanceType() == 0xc && unk954 > 0.0f))
    {
        return false;
    }
    int st = movementState;
    unk958 = (unsigned char)st;
    int found = 0;
    wchar_t* text = *(wchar_t**)((char*)event + 0x1c);
    std::wstring s(text);
    if (((ECBase::ECString*)&s)->Find(L"|Scuff", 0) != -1)
        found = 1;
    int* k = (int*)key;
    k[0] = 5;
    unsigned int row = GetSurfaceSoundRow();
    k[1] = row;
    // The relative-offset form preserves the original register allocation.
    char* materialEnd = (char*)this + unk950;
    k[2] = materialEnd - (char*)this;
    k[3] = found;
    return true;
}
