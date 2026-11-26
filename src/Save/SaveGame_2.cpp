#include "ECBase/ECString.h"
#include "SaveGame.h"
#include <string.h>
#include "Gff4/RootedFile.h"
#include <vector>
#include "Gff4/Template.h"
#include "SmartData/Attribute.h"
#include "Stub.h"
#include "CCCreatureStats.h"
#include "CAppearance.h"

namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    const ECBase::ECString* Find(const ECBase::ECString& name);
};
}

// Complete the inline operations omitted from the verified declarations.


__forceinline void AddFieldInline(Gff4::Template& tmpl, unsigned int id, unsigned int value)
{
    tmpl.AddField(id, Gff4::FieldType(value));
}

namespace AIMaster {
int __cdecl DefineSaveStruct(void* gffSchema);
}

namespace EC {
namespace WorldTimer {
int __cdecl DefineSaveStruct(void* p);
}
}

namespace Gff4 {
class BlockRef {
public:
    void* a;
    unsigned int b;
    unsigned int c;
    bool HasField(unsigned int id);
    void SetStringById(unsigned int id, void* value);
    void SetStringById(unsigned int id, const ECBase::ECString& value);
    void SetInt32(unsigned int fieldId, const int& value);
};
}




class CreatureAbilities {
public:
    ECBase::ECString GetModuleListWithCurrent();
    ECBase::ECString GetModuleOverrideListWithCurrent();
};







class CCCreature {
public:
    CCCreatureStats* GetStats();
    int GetLevel();
    int GetRacialType();
    char pad0[0x7b0];
    CAppearance* appearance;
    char pad1[0x10];
    SmartData::Attribute<CCCreatureStats*> stats;
};

class CCParty {
public:
    unsigned int GetHero();
};

class CCModule;

class Journal {
public:
    char pad0[0x1a4];
    LocString storyText;
};

class CCPlayer {
public:
    unsigned int GetControlledCreatureAreaId();
    int ForScript_GetPlayTime();
};

class CCArea {
public:
    char pad0[0x158];
    LocString areaName;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
    CCModule* GetModule();
    Journal* GetJournal();
    CCArea* GetAreaById(unsigned int id);
    char pad0[0xd0];
    CCPlayer* player;
};



extern CClientExoApp* g_clientExoApp;

// From src/Save/0x00643D00_SaveGame_CharacterSavesFolder.cpp
// FUNCTION: 0x00643D00
ECBase::ECString __cdecl SaveGame::CharacterSavesFolder(const ECBase::ECString* characterFolder)
{
    const ECBase::ECString* folder = characterFolder;
    ECBase::ECString result;
    ECBase::ECString::Format(&result, L"%ls%ls\\Saves",
        ECFileAccess::Aliases::Get()->Find(L"PLAYERS")->c_str(), folder->c_str());
    return result;
}

// From src/Save/0x006478B0_SaveGame_BuildGameStateTemplate.cpp
// FUNCTION: 0x006478B0
unsigned int __stdcall SaveGame::BuildGameStateTemplate(void* file)
{
    unsigned int uVar1 = AIMaster::DefineSaveStruct(file);
    unsigned int uVar2 = EC::WorldTimer::DefineSaveStruct(file);
    Gff4::Template tmpl(0x54534d47);
    AddFieldInline(tmpl, 0x413c, uVar2 | 0x40000000);
    AddFieldInline(tmpl, 0x40fc, uVar1 | 0x40000000);
    AddFieldInline(tmpl, 0x40f2, 5U);
    return ((Gff4::RootedFile*)file)->AddTemplate(&tmpl);
}

// From src/Save/0x00648110_SaveGame_WriteMetadata.cpp
// FUNCTION: 0x00648110
void SaveGame::WriteMetadata(void* saveName)
{
    void* name = saveName;
    Gff4::BlockRef root;
    CreateMetaFile();
    GetMetaRootStruct(&root);
    if (root.a != 0) {
        CClientExoApp* app = g_clientExoApp;
        CCCreature* creature = app->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
        if (root.HasField(0x41a7) && creature != 0) {
            Stub* s = (Stub*)((char*)creature + 0xd4);
            LocString* name = ((LocString*)(s->GetAddress_0xC()));
            root.SetStringById(0x41a7, name->GetText());
        }
        if (root.HasField(0x41a8)) {
            root.SetStringById(0x41a8, name);
        }
        CCCreatureStats* stats = creature->GetStats();
        CreatureAbilities* abil = stats->creatureAbilities;
        if (abil != 0 && g_clientExoApp != 0) {
            if (g_clientExoApp->GetModule() != 0) {
                if (root.HasField(0x41a9)) {
                    root.SetStringById(0x41a9, abil->GetModuleListWithCurrent());
                }
                if (root.HasField(0x41aa)) {
                    root.SetStringById(0x41aa, abil->GetModuleOverrideListWithCurrent());
                }
            }
        }
        LocString local;
        unsigned int areaId = g_clientExoApp->player->GetControlledCreatureAreaId();
        CCArea* area = g_clientExoApp->GetAreaById(areaId);
        if (area != 0) {
            local.resolved = area->areaName.resolved;
            local.stringId = area->areaName.stringId;
            local.text = area->areaName.text;
            local.tlkFlag = area->areaName.tlkFlag;
            local.hasText = area->areaName.hasText;
            local.isLiteral = area->areaName.isLiteral;
        }
        root.SetStringById(0x41a0, local.GetText());
        Journal* journal = g_clientExoApp->GetJournal();
        root.SetStringById(0x407f, journal->storyText.GetText());
        {
            CCPlayer* player = g_clientExoApp->player;
            int playTime = 0;
            if (player != 0) {
                playTime = player->ForScript_GetPlayTime();
            }
            root.SetInt32(0x41a1, playTime);
        }
        if (creature != 0) {
            root.SetInt32(0x41a2, creature->GetLevel());
            CCCreatureStats* s2 = creature->stats.Get();
            if (s2 != 0) {
                root.SetInt32(0x41a3, s2->GetClass());
                root.SetInt32(0x41a6, s2->GetBackground());
            }
            root.SetInt32(0x41a5, creature->GetRacialType());
            CAppearance* ap = creature->appearance;
            if (ap != 0) {
                root.SetInt32(0x41a4, ap->gender);
            }
        }
    }
}
