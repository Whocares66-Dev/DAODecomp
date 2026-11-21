// Candidate for 0x006A0220 CCCreature::PlayImpactSound. Check: python tools/daocheck.py <this file>

#include "CRules.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wstring();
    wstring(const char* text);
    ~wstring();
    void operator=(const wstring& other);
    wchar_t buf[8];
    int pad0;
    int size;
    int pad1;
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString(const char* text) : std::wstring(text) {}
    bool operator==(const ECString& other);
    std::wstring Trim(const wchar_t* chars);
    unsigned int Crc32();
};
}

class String {
public:
    std::wstring ToLowerAscii();
};







class SoundName;
class SoundPlayParams;

class SoundManager {
public:
    static void* Get();
    bool PlayOneShot(SoundName* path, void* pos, bool loadProject, SoundPlayParams* params);
};

class CAppearance {
public:
    int GetSlotMaterialType(bool slot);
};

extern CRules* g_rules;
extern wchar_t DAT_00ADEE0C;

class CCCreature {
public:
    char pad0[0x7B0];
    CAppearance* appearance;
    void PlayImpactSound(int weaponMaterial, int eventId);
};

// FUNCTION: 0x006A0220
void CCCreature::PlayImpactSound(int weaponMaterial, int eventId)
{
    bool bVar2 = false;
    int local_88;

    local_88 = appearance->GetSlotMaterialType(bVar2);
    C2DASource* table = g_rules->gdaStore->FindTable(0x59);
    if (table != 0)
    {
        table->GetIntByRowId(local_88, 0xbb8ad13b, &local_88);
    }
    std::wstring name;
    table = g_rules->gdaStore->FindTable(0x99);
    if (table != 0)
    {
        table->GetStringByRowId(local_88, 0xb49ca166, &name);
    }
    if (name.size == 0 || ((ECBase::ECString*)&name)->operator==(ECBase::ECString("INVALID")))
        name = std::wstring("Unknown");
    unsigned int crc = ((ECBase::ECString*)&((String*)&((ECBase::ECString*)&name)->Trim(&DAT_00ADEE0C))->ToLowerAscii())->Crc32();
    std::wstring result;
    table = g_rules->gdaStore->FindTable(0x9a);
    if (table != 0)
    {
        if (table->GetStringByRowId(weaponMaterial, crc, &result))
        {
            ((SoundManager*)SoundManager::Get())->PlayOneShot((SoundName*)&result, (void*)eventId, false, 0);
        }
    }
}



