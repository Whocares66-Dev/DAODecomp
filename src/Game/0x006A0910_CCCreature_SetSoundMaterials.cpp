// Candidate for 0x006A0910 CCCreature::SetSoundMaterials.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// These temporaries use the game's out-of-line construction and destruction.
class StringTemporary {
    wchar_t buffer[8];
    unsigned tail[(sizeof(std::wstring) - sizeof(wchar_t[8])) / sizeof(unsigned)];
    void FUN_004C4140(const char*);
    void FUN_004C0DB0();
public:
    explicit StringTemporary(const char* text) { FUN_004C4140(text); }
    ~StringTemporary() { FUN_004C0DB0(); }
    ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(this); }

};

class String {
public:
    StringTemporary ToLowerAscii();
};

typedef StringTemporary (ECBase::ECString::*TrimMethod)(void*);

#include "CRules.h"

extern CRules* g_rules;
extern char DAT_00ADEE0C[];

class CAppearance {
public:
    int pad0[0x58 / 4];
    unsigned short appearanceType;  // 0x58
    unsigned short GetSlotBaseItem(unsigned char slot);
    int GetSlotMaterialType(unsigned char slot);
    int GetSlotSoundMatType(unsigned int slot);
};

class CCCreature {
public:
    int pad0[0x7B0 / 4];
    CAppearance* appearance;          // 0x7B0
    char pad1[0x930 - 0x7B4];
    int field930;                     // 0x930
    int field934;                     // 0x934
    int mainHandSoundMaterial;        // 0x938
    int offHandSoundMaterial;         // 0x93C
    char pad2[0x950 - 0x940];
    int field950;                     // 0x950
    void SetSoundMaterials(bool keepFootstepAndSize);
};

// FUNCTION: 0x006A0910
void CCCreature::SetSoundMaterials(bool keepFootstepAndSize)
{
    CAppearance* app = appearance;
    unsigned short appearanceType = app->appearanceType;
    if (!keepFootstepAndSize) {
        StringTemporary name1("Unknown");
        g_rules->GetString(2, appearanceType, 0xda48e219, &name1);
        field950 = ((String*)&(name1.value().*reinterpret_cast<TrimMethod>(&ECBase::ECString::Trim))(DAT_00ADEE0C))->ToLowerAscii().value().Crc32();
        StringTemporary name2("Unknown");
        g_rules->GetString(2, appearanceType, 0xc7cb6561, &name2);
        field934 = ((String*)&(name2.value().*reinterpret_cast<TrimMethod>(&ECBase::ECString::Trim))(DAT_00ADEE0C))->ToLowerAscii().value().Crc32();
    }
    mainHandSoundMaterial = -1;
    offHandSoundMaterial = -1;
    unsigned int row = appearanceType;
    unsigned char flag9a = 0;
    g_rules->GetBool(2, row, 0x5b8d212, &flag9a);
    int slot = 3;
    unsigned short base3 = app->GetSlotBaseItem(slot);
    if (flag9a != 0 || base3 == 0xffff) {
        g_rules->GetInt(2, row, 0x7d86f95a, &mainHandSoundMaterial);
    }
    unsigned short base4 = app->GetSlotBaseItem(4);
    if (flag9a != 0 || base4 == 0xffff) {
        g_rules->GetInt(2, row, 0x7d86f95a, &offHandSoundMaterial);
        if (flag9a != 0) goto LAB_006a0bff;
    }
    {
        int a;
        int b;
        int c;
        int d;
        g_rules->GetInt(6, base3, 0x1de44006, &a);
        b = -1;
        g_rules->GetInt(6, base3, 0x7e0505a1, &b);
        unsigned int row2 = (unsigned short)base4;
        g_rules->GetInt(6, row2, 0x1de44006, &c);
        d = -1;
        g_rules->GetInt(6, row2, 0x7e0505a1, &d);
        if (base3 != 0xffff) {
            mainHandSoundMaterial = b;
        }
        if (base4 != 0xffff) {
            offHandSoundMaterial = d;
        }
    }
LAB_006a0bff:
    int* out = &field930;
    *out = 0;
    int iVar6 = app->GetSlotMaterialType(0);
    g_rules->GetInt(2, row, 0x8ea8dc24, out);
    unsigned char flag99 = 0;
    g_rules->GetBool(2, row, 0x429ca38f, &flag99);
    if (flag99 == 0 && 0 < iVar6) {
        C2DASource* table = g_rules->gdaStore->FindTable(0x59);
        if (table != 0) {
            table->GetIntByRowId(iVar6, 0xbb8ad13b, out);
        }
        iVar6 = app->GetSlotSoundMatType(0);
        if (0 < iVar6) {
            *out = iVar6;
        }
    }
    iVar6 = *out;
    if (iVar6 < 10 || iVar6 == 0xe || iVar6 == 0xf || (0x13 <= iVar6 && iVar6 <= 0x16) || 0x1a <= iVar6) {
        *out = 0x10;
    }
}
