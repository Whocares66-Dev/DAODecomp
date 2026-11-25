#include <string>
#include "CResRef.h"
#include "CResGFF.h"
#include "CCObject.h"
#include "CAppearance.h"
#include "CCCreatureStats.h"
#include "CCCombatData.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
// Candidate for 0x006C06F0 CCCreature::ReadFields. Check: python tools/daocheck.py <this file>



#include "ResRef.h"









// FUNCTION: 0x006C06F0
int CCCreature::ReadFields(CResGFF* gff, unsigned int* gffStruct, unsigned int flags)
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
                soundSetName_988 = name;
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
    CResRef dlgRes = gff->ReadFieldCResRef(structHandle, "DialogResRef", &dialogSuccess, resRef);
    if (dialogSuccess != 0)
    {
        resRef.CopyLowered(dlgRes);
        dialogNotEmpty = resRef.IsNotEmpty() != 0;
    }
    if (flags == 2)
    {
        ApplySpawnDead();
        ChooseAmbientIdle();
    }
    return 1;
}
