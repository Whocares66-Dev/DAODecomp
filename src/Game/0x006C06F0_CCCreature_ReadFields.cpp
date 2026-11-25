// Candidate for 0x006C06F0 CCCreature::ReadFields. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring();
    wstring(int) {}
    ~wstring();
    wstring& operator=(const wstring& other);
    unsigned int rfind(wchar_t c) const;
    wstring substr(unsigned int pos, unsigned int len) const;
    char data[24]; int alignment;
};
}

#include "ResRef.h"
class CResRef {
public:
    char data[65];
    void ToString(void* p) { ((ResRef*)this)->ToString(p); }
    CResRef() {}
    CResRef(const char* name) { FromCString(name); }
    void* FromCString(const char* name);
    int IsNotEmpty();
    CResRef CopyLowered(const CResRef& src);
};

class CResGFF {
public:
    int ReadFieldINT(unsigned int* structHandle, const char* label, int* success, int defaultValue);
    unsigned char ReadFieldBYTE(unsigned int* structHandle, const char* label, int* success, int defaultValue);
    unsigned char ReadFieldBYTE(unsigned int* structHandle, const char* label, int* success, unsigned char defaultValue);
    unsigned int ReadFieldDWORD(unsigned int* structHandle, const char* label, int* success, unsigned int defaultValue);
    float ReadFieldFLOAT(unsigned int* structHandle, const char* label, int* success, float defaultValue);
    CResRef ReadFieldCResRef(unsigned int* structHandle, const char* label, int* success, const CResRef& defaultValue);
    std::wstring ReadFieldCExoString(unsigned int* structHandle, const char* label, int* success, const std::wstring& defaultValue);
    int GetFieldType(unsigned int* structHandle, const char* label, int index);
};

class CCObject {
public:
    int ReadFields(CResGFF* gff, unsigned int* structHandle, unsigned int flags);
    bool CreateAnimBase(unsigned int kind);
    void SetObjectInteractive(bool value);
};

class CAppearance {
public:
    virtual ~CAppearance();
    virtual void ReadFields(CResGFF* gff, unsigned int* structHandle, unsigned int flags);
    unsigned int GetModelKind(unsigned char original);
};

class CCCreatureStats {
public:
    virtual ~CCCreatureStats();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void LoadFromTemplate(CResGFF* gff, unsigned int* structHandle, unsigned int flags);
};

namespace SmartData {
template<class T> class Attribute {
public:
    virtual ~Attribute();
    virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
    virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30();
    virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40();
    virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50();
    virtual void vf54(int value);
    T Get();
    char rest[0xC];
};
}

class CCCombatData {
public:
    char pad0[0xA];
    bool templateWeaponsDrawn;  // +0xA
};

class CCCreature {
public:
    virtual ~CCCreature();                                   // 0
    virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
    virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30();
    virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40();
    virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50();
    virtual void vf54(); virtual void vf58();
    virtual int ReadFields(CResGFF* gff, unsigned int* structHandle, unsigned int flags); // 23
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90();
    virtual void vf94(); virtual void vf98(); virtual void vf9C(); virtual void vfA0();
    virtual void vfA4(); virtual void vfA8(); virtual void vfAC(); virtual void vfB0();
    virtual void vfB4(); virtual void vfB8(); virtual void vfBC(); virtual void vfC0();
    virtual void vfC4(); virtual void vfC8(); virtual void vfCC(); virtual void vfD0();
    virtual void vfD4(); virtual void vfD8(); virtual void vfDC(); virtual void vfE0();
    virtual void vfE4(); virtual void vfE8(); virtual void vfEC(); virtual void vfF0();
    virtual void vfF4(); virtual void vfF8(); virtual void vfFC(); virtual void vf100();
    virtual void vf104(); virtual void vf108(); virtual void vf10C(); virtual void vf110();
    virtual void vf114(); virtual void vf118(); virtual void vf11C(); virtual void vf120();
    virtual void vf124(); virtual void vf128(); virtual void vf12C(); virtual void vf130();
    virtual void vf134(); virtual void vf138(); virtual void vf13C(); virtual void vf140();
    virtual void vf144(); virtual void vf148(); virtual void vf14C(); virtual void vf150();
    virtual void vf154(); virtual void vf158(); virtual void vf15C(); virtual void vf160();
    virtual void vf164(); virtual void vf168(); virtual void vf16C();
    virtual void ForScript_SetGroupId(unsigned int group);   // 92 (0x170)
    virtual void vf174(); virtual void vf178(); virtual void vf17C(); virtual void vf180();
    virtual void vf184();
    virtual void SetPlotGiver(bool flag);                    // 98 (0x188)
    virtual void vf18C(); virtual void vf190(); virtual void vf194(); virtual void vf198();
    virtual void vf19C(); virtual void vf1A0(); virtual void vf1A4(); virtual void vf1A8();
    virtual void vf1AC(); virtual void vf1B0(); virtual void vf1B4(); virtual void vf1B8();
    virtual void vf1BC();
    virtual void SetTag(const std::wstring& tag);                          // 112 (0x1C0)
    virtual void vf1C4(); virtual void vf1C8(); virtual void vf1CC(); virtual void vf1D0();
    virtual void vf1D4(); virtual void vf1D8();

    int GetRacialType();
    void SetRacialType(int race);
    void SetIsPlayerCharacter(unsigned char isPlayerCharacter);
    void SetStealthEnabled(int enabled);
    void ChooseAmbientIdle();
    void ApplySpawnDead();
    void LoadEquipItemList(CResGFF* gff, unsigned int* structHandle, bool replaceInventory);
    void ForScript_SetSoundSet(std::wstring* name, bool flag);

    char pad_0004[0xB8 - 4];
    char tagText[0x1C];                                      // +0xB8 (default for Tag)
    char pad_00D4[0x25A - 0xD4];
    unsigned char isPlotGiver;                               // +0x25A
    char pad_025B[0x3C0 - 0x25B];
    unsigned int groupId;                                    // +0x3C0
    char pad_03C4[0x3D8 - 0x3C4];
    CResRef dialogResRef;                                    // +0x3D8
    char pad_041C[0x42C - 0x419];
    bool interactive;                               // +0x42C
    char pad_042D[0x4B0 - 0x42D];
    SmartData::Attribute<int> rank;                          // +0x4B0
    char pad_04C0[0x7B0 - 0x4C0];
    CAppearance* appearance;                                 // +0x7B0
    char pad_07B4[0x7C4 - 0x7B4];
    SmartData::Attribute<CCCreatureStats*> stats;            // +0x7C4
    bool charType;                                  // +0x7D4
    char pad_07D5[0x7E8 - 0x7D5];
    int package;                                             // +0x7E8
    int packageAI;                                           // +0x7EC
    int stealthMode;                                         // +0x7F0
    float stealthRadius;                                     // +0x7F4
    char pad_07F8[0x860 - 0x7F8];
    bool dlgNotEmpty;                                        // +0x860
    char pad_0861[0x988 - 0x861];
    std::wstring soundSetName;                               // +0x988
    char pad_09A4[0xB94 - 0x9A4];
    int trackable;                                           // +0xB94
    char pad_0B98[0xBD0 - 0xB98];
    int treasureCategory;                                    // +0xBD0
    int combatantType;                                       // +0xBD4
    int canDiePermanently;                                   // +0xBD8
    char pad_0BDC[0xC60 - 0xBDC];
    CCCombatData* combatData;                                // +0xC60
    char pad_0C64[0xCF8 - 0xC64];
    int importance;                                          // +0xCF8
};

// FUNCTION: 0x006C06F0
int CCCreature::ReadFields(CResGFF* gff, unsigned int* structHandle, unsigned int flags)
{
    int success;
    ((CCObject*)this)->ReadFields(gff, structHandle, flags);
    importance = gff->ReadFieldINT(structHandle, "Importance", &success, importance);
    appearance->ReadFields(gff, structHandle, flags);
    ((CCObject*)this)->CreateAnimBase(appearance->GetModelKind(0));
    stats.Get()->LoadFromTemplate(gff, structHandle, flags);
    SetTag(gff->ReadFieldCExoString(structHandle, "Tag", &success, *(std::wstring*)tagText));
    int race = GetRacialType();
    race = gff->ReadFieldINT(structHandle, "Race", &success, race);
    SetRacialType(race);
    unsigned int oldGroup = groupId;
    ForScript_SetGroupId(gff->ReadFieldDWORD(structHandle, "GroupId", &success, oldGroup));
    int oldPackage = package;
    package = gff->ReadFieldINT(structHandle, "Package", &success, oldPackage);
    int oldPackageAI = packageAI;
    packageAI = gff->ReadFieldINT(structHandle, "PackageAI", &success, oldPackageAI);
    SmartData::Attribute<int>* rankAttr = &rank;
    int rankCur = rankAttr->Get();
    int rankRead = gff->ReadFieldINT(structHandle, "Rank", &success, rankCur);
    rankAttr->vf54(rankRead);
    int oldTreasureCategory = treasureCategory;
    treasureCategory = gff->ReadFieldINT(structHandle, "TreasureCategory", &success, oldTreasureCategory);
    int oldCombatant = combatantType;
    combatantType = gff->ReadFieldINT(structHandle, "Combatant", &success, oldCombatant);
    if (gff->GetFieldType(structHandle, "SoundSet", -1) == 0xb)
    {
        CResRef ref = gff->ReadFieldCResRef(structHandle, "SoundSet", &success, CResRef(""));
        if (success != 0)
        {
            if (ref.IsNotEmpty())
            {
                std::wstring name;
                ref.ToString(&name);
                unsigned int pos = name.rfind(L'.');
                if (pos != 0xffffffff)
                    name = name.substr(0, pos);
                soundSetName = name;
                ForScript_SetSoundSet(&name, false);
            }
        }
    }
    int oldNoPerm = canDiePermanently;
    canDiePermanently = gff->ReadFieldBYTE(structHandle, "NoPermDeath", &success, oldNoPerm);
    bool ct = charType;
    SetIsPlayerCharacter(gff->ReadFieldBYTE(structHandle, "CharType", &success, (unsigned char)ct));
    bool selectable = interactive;
    unsigned char sel = gff->ReadFieldBYTE(structHandle, "IsSelectable", &success, (unsigned char)selectable);
    ((CCObject*)this)->SetObjectInteractive(sel != 0);
    SetPlotGiver(gff->ReadFieldBYTE(structHandle, "IsPlotGiver", &success, isPlotGiver) != 0);
    trackable = gff->ReadFieldINT(structHandle, "Trackable", &success, trackable);
    unsigned char wd = combatData->templateWeaponsDrawn;
    combatData->templateWeaponsDrawn = gff->ReadFieldBYTE(structHandle, "WeaponsDrawn", &success, (unsigned char)wd) != 0;
    int sm = gff->ReadFieldBYTE(structHandle, "StealthMode", &success, (unsigned char)stealthMode);
    SetStealthEnabled(sm);
    stealthRadius = gff->ReadFieldFLOAT(structHandle, "StealthRadius", &success, stealthRadius);
    LoadEquipItemList(gff, structHandle, true);
    int dialogSuccess = 0;
    CResRef dlgRes = gff->ReadFieldCResRef(structHandle, "DialogResRef", &dialogSuccess, dialogResRef);
    if (dialogSuccess != 0)
    {
        dialogResRef.CopyLowered(dlgRes);
        dlgNotEmpty = dialogResRef.IsNotEmpty() != 0;
    }
    if (flags == 2)
    {
        ApplySpawnDead();
        ChooseAmbientIdle();
    }
    return 1;
}
