#include "Gff4/BlockRef.h"
#include "SaveGame.h"
#include "CResRef.h"
#include "GroupHostility.h"
#include "WorldMap.h"
#include "CAmbientDialogManager.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "ScriptVariableTable.h"

// best attempt, score 24 (0 = match), terra@api, from a run that did not finish (no-result: rate limited: openai usage limit: HTTP 429, wait 0.762 s)
#include <xmmintrin.h>
#include "ResRef.h"
#include "ECBase/ECString.h"


struct Vec3 { float x,y,z; int pad[4]; };
struct __declspec(align(16)) Vector { float x,y,z,w; };

class Journal { public: void ReadFromSave(void* save); };
class ArmyControl { public: void ReadFromSave(Gff4::BlockRef* saveStruct); };

extern CClientExoApp* g_clientExoApp;
extern unsigned int g_timeBeforeDecay;
extern ECBase::ECString g_emptyString;
// FUNCTION: 0x005FF8B0
bool CCModule::ReadFromSave()
{
    bool result = false;
    if (g_clientExoApp->saveGame != 0) {
        Gff4::BlockRef saveStruct;
        g_clientExoApp->saveGame->GetCampaignStruct(&saveStruct);
        if (saveStruct.block != 0) {
            ECBase::ECString s1(unkCC[4].ToCString());
            unkCC[4].SetFromWString(saveStruct.GetStringById(0x42cc, &s1));
            ECBase::ECString s2(unkCC[72]);
            unkCC[72] = saveStruct.GetStringById(0x42cd, &s2);
            unsigned int tmp;
            Vec3 v;
            v.x = 0.0; v.y = 0.0; v.z = 0.0;
            unkCC[132] = *(__m128*)&saveStruct.ReadVector3ById(0x42ce, &v);
            v.x = 1.0; v.y = 0.0; v.z = 0.0;
            unkCC[148] = *(__m128*)&saveStruct.ReadVector3ById(0x42cf, &v);
            if (!saveStruct.IsFieldUnset(0x4073)) {
                tmp = g_timeBeforeDecay;
                g_timeBeforeDecay = saveStruct.GetRawDword(0x4073, &tmp);
            } else {
                g_timeBeforeDecay = 60000;
            }
            variableTable.ReadFromSave(&saveStruct, 0, true);
            GroupHostility* hostility = g_clientExoApp->groupHostility;
            hostility->Load(&saveStruct);
            Gff4::BlockRef ec = saveStruct.GetStructField(0x4078);
            if (ec.block != 0 && journal != 0) journal->ReadFromSave(&ec);
            Gff4::BlockRef blocks[2];
            Gff4::BlockRef& f8 = blocks[1];
            f8.Gff4::BlockRef::BlockRef(saveStruct.GetStructField(0x418c));
            if (f8.block != 0 && worldMap != 0) worldMap->ReadFromSave(&f8);
            Gff4::BlockRef& f104 = blocks[0];
            f104.Gff4::BlockRef::BlockRef(saveStruct.GetStructField(0x41c8));
            if (f104.block != 0 && armyControl != 0) armyControl->ReadFromSave(&f104);
            tmp = 0;
            ECBase::ECString str = saveStruct.GetStringById(0x3e8e, &tmp);
            if (((ECBase::ECString*)&str)->operator!=(&g_emptyString)) result = true;
            CAmbientDialogManager::Get()->ReadFromSave(&saveStruct);
        }
    }
    return result;
}



