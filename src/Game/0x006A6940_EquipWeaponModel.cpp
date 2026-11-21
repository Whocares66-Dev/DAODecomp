#include <windows.h>
#include "CRules.h"  // verified class header (tools/adopt.py)

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& s);
    const wchar_t* c_str() const { return cap >= 8 ? st.ptr : st.buf; }
    int unk0;
    union { wchar_t* ptr; wchar_t buf[8]; } st;
    unsigned size;
    unsigned cap;
};
}

class TintBlock {
public:
    TintBlock();
    std::wstring text;
    int pad[40];
};

namespace ECBase { namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
} }

class AnimBaseWield;
class CAppearance;

bool __cdecl LoadWeaponAndApplyTint(void* animBase, void* a2, void* tint, int slot, void* a5, void* a6);
bool __cdecl AttachWeaponPart(AnimBaseWield* p1, CAppearance* p2, unsigned char p3, unsigned char p4);

class AnimBaseWield {
public:
    static bool ApplyHeraldry(AnimBaseWield* wield, int slot, unsigned char heraldryId);
};

class CAppearance {
public:
    unsigned char GetSlotVariation(unsigned char slot);
    unsigned short GetSlotBaseItem(unsigned char slot);
    unsigned char GetSlotHeraldry(unsigned char slot);
    bool LoadSlotTints(void* record, unsigned int slot);
};



extern CRules* g_rules;

namespace Items {
std::wstring GetVariationModelName(unsigned short baseItem, unsigned char variation);
}

// FUNCTION: 0x006A6940
bool EquipWeaponModel(unsigned int slot, CAppearance* app, AnimBaseWield* wield, volatile unsigned int p4)
{
    std::wstring name;
    name = Items::GetVariationModelName(app->GetSlotBaseItem((unsigned char)slot), app->GetSlotVariation((unsigned char)slot));
    if (name.size != 0) {
        ECBase::ECString::Format(&name, (unsigned short*)L"%s%s", L"w_", name.c_str());
    }
    TintBlock tint;
    app->LoadSlotTints(&tint, slot);
    bool ok = LoadWeaponAndApplyTint(wield, &name, &tint, slot, (void*)p4, (void*)1);
    if (!ok) {
        return false;
    }
    AnimBaseWield::ApplyHeraldry(wield, slot, app->GetSlotHeraldry((unsigned char)slot));
    int c1 = -1;
    int c2 = -1;
    if (g_rules->GetInt(6, app->GetSlotBaseItem((unsigned char)slot), 0x7083f7d4, &c1)) {
        if (g_rules->GetInt(6, app->GetSlotBaseItem((unsigned char)slot), 0xa4c2c80b, &c2)) {
            unsigned char part = ((unsigned char)slot == 3) ? (unsigned char)c1 : (unsigned char)c2;
            if (!AttachWeaponPart(wield, app, (unsigned char)slot, part)) {
                return false;
            }
        }
    }
    return true;
}







