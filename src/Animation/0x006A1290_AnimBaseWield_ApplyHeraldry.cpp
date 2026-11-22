// Candidate for 0x006A1290 AnimBaseWield::ApplyHeraldry.

#include "CRules.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wchar_t buf[8];
    int pad[3];
};
}



extern CRules* g_rules;

class AnimBase {
public:
    virtual ~AnimBase();
    char pad0[0xC];
    unsigned char flags;
    char pad1[3];
    void* sceneInstance;
};

class AnimBaseWield : public AnimBase {
public:
    bool SetWeaponHeraldryMap(unsigned char slot, void* heraldryMap);
    static bool ApplyHeraldry(AnimBaseWield* wield, int slot, unsigned char heraldryId);
};

// FUNCTION: 0x006A1290
bool AnimBaseWield::ApplyHeraldry(AnimBaseWield* wield, int slot, unsigned char heraldryId)
{
    bool result = false;
    if (wield != 0 && (wield->flags & 2) != 0) {
        std::wstring text;
        C2DASource* table = g_rules->gdaStore->FindTable(99);
        table->GetStringByRowId(heraldryId, 0x34312823, &text);
        result = wield->SetWeaponHeraldryMap((unsigned char)slot, &text);
    }
    return result;
}
