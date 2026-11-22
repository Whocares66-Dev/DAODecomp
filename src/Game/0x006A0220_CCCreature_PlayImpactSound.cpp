// Candidate for 0x006A0220 CCCreature::PlayImpactSound. Check: python tools/daocheck.py <this file>

#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

// Own the verified string layout using the game's out-of-line lifetime routines.
class StringTemporary {
    wchar_t storage[sizeof(std::wstring) / sizeof(wchar_t)];
    StringTemporary* FUN_004C0D90();
    void FUN_004C2AB0(const StringTemporary&);
    StringTemporary* FUN_004C4140(const char*);
    void FUN_004C0DB0();
public:
    __forceinline StringTemporary() { FUN_004C0D90(); }
    __forceinline void operator=(const StringTemporary& value) { FUN_004C2AB0(value); }
    __forceinline unsigned size() const { return ((const std::wstring*)this)->_Mysize; }
    __forceinline StringTemporary(const char* text) { FUN_004C4140(text); }
    __forceinline ~StringTemporary() { FUN_004C0DB0(); }
    __forceinline operator const ECBase::ECString&() const { return *(const ECBase::ECString*)this; }
};
class NarrowString_FUN_004C4140 : public StringTemporary {
public:
    explicit NarrowString_FUN_004C4140(const char*);
};
// Trim returns the same verified string layout; retain the game's out-of-line cleanup.
typedef StringTemporary (ECBase::ECString::*TrimWithGameLifetime)(void*);
class String {
public:
    StringTemporary ToLowerAscii();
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
    StringTemporary name;
    table = g_rules->gdaStore->FindTable(0x99);
    if (table != 0)
    {
        table->GetStringByRowId(local_88, 0xb49ca166, &name);
    }
    if (name.size() == 0 || ((ECBase::ECString*)&name)->operator==(StringTemporary("INVALID")))
        name = NarrowString_FUN_004C4140("Unknown");
    unsigned int crc = ((ECBase::ECString*)&((String*)&(((ECBase::ECString*)&name)->*reinterpret_cast<TrimWithGameLifetime>(&ECBase::ECString::Trim))(&DAT_00ADEE0C))->ToLowerAscii())->Crc32();
    StringTemporary result;
    table = g_rules->gdaStore->FindTable(0x9a);
    if (table != 0)
    {
        if (table->GetStringByRowId(weaponMaterial, crc, &result))
        {
            ((SoundManager*)SoundManager::Get())->PlayOneShot((SoundName*)&result, (void*)eventId, false, 0);
        }
    }
}









