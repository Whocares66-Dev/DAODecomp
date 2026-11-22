// Candidate for 0x006A51C0 CCCreature::GetSyncTreeName.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "TwoDimArrayCache.h"  // verified class header (tools/adopt.py)
struct StringAssignment {
    std::wstring& FUN_004C2AB0(const std::wstring& other);
};

class AppearanceCache;
extern AppearanceCache g_appearanceCache;
extern ECBase::ECString g_emptyString;

class CAppearance {
public:
    int pad0[0x58 / 4];
    unsigned short appearanceType;  // 0x58
};

class CCCreature {
public:
    int pad0[0x7B0 / 4];
    CAppearance* appearance;        // 0x7B0
    bool GetSyncTreeName(void* outName);
};

// FUNCTION: 0x006A51C0
bool CCCreature::GetSyncTreeName(void* outName)
{
    CAppearance* a = appearance;
    bool result = false;
    if (a != 0)
    {
        void* entry = reinterpret_cast<TwoDimArrayCache*>(&g_appearanceCache)->GetEntry(a->appearanceType);
        StringAssignment* s = static_cast<StringAssignment*>(outName);
        s->FUN_004C2AB0(*reinterpret_cast<const std::wstring*>(static_cast<char*>(entry) + 0x60));
        ECBase::ECString* out = (ECBase::ECString*)outName;
        result = out->operator!=(&g_emptyString);
    }
    return result;
}
