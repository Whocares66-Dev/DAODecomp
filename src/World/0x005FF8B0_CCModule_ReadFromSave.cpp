
// best attempt, score 24 (0 = match), terra@api, from a run that did not finish (no-result: rate limited: openai usage limit: HTTP 429, wait 0.762 s)
#include <xmmintrin.h>
#include "ResRef.h"

namespace std {
class wstring {
public:
    int unk0;
    wchar_t buf[8];
    int length, capacity;
    wstring(const char* s);
    wstring(const wstring& source);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}
namespace ECBase {
class ECString {
public:
    int pad[7];
    bool operator!=(ECString* other);
};
}
struct Vec3 { float x,y,z; int pad[4]; };
struct __declspec(align(16)) Vector { float x,y,z,w; };
namespace Gff4 {
class BlockRef {
public:
    void* a; int b,c;
    std::wstring GetStringById(unsigned int id, void* defaultValue);
    unsigned int GetRawDword(unsigned int id, unsigned int* value);
    BlockRef GetStructField(unsigned int id);
    bool IsFieldUnset(unsigned int id);
    Vector ReadVector3ById(unsigned int label, void* defaultValue);
};
}
class SaveGame { public: void GetCampaignStruct(void* outHandle); };
class CResRef : public ResRef { public: CResRef SetFromWString(const std::wstring& wstring); };
class GroupHostility { public: void Load(void* saveReader); };
class Journal { public: void ReadFromSave(void* save); };
class WorldMap { public: void ReadFromSave(void* saveStruct); };
class ArmyControl { public: void ReadFromSave(Gff4::BlockRef* saveStruct); };
class CAmbientDialogManager { public: static CAmbientDialogManager* Get(); void ReadFromSave(Gff4::BlockRef* saveStruct); };
class ScriptVariableTable { public: char pad[0xd4]; void ReadFromSave(void* saveStruct, int a, bool b); };
class CClientExoApp { public: char pad0[0x14c]; SaveGame* saveGame; char pad1[0x1b0 - 0x150]; GroupHostility* groupHostility; };
extern CClientExoApp* g_clientExoApp;
extern unsigned int g_timeBeforeDecay;
extern ECBase::ECString g_emptyString;
class CCModule {
public:
    char pad0[0xD0];
    CResRef resRef;
    std::wstring name114;
    char pad1[0x150 - 0x114 - sizeof(std::wstring)];
    __m128 pos150;
    __m128 pos160;
    char pad2[0x394 - 0x170];
    ScriptVariableTable variableTable;
    char pad3[0x48c - 0x394 - sizeof(ScriptVariableTable)];
    WorldMap* worldMap;
    Journal* journal;
    ArmyControl* armyControl;
    bool ReadFromSave();
};
// FUNCTION: 0x005FF8B0
bool CCModule::ReadFromSave()
{
    bool result = false;
    if (g_clientExoApp->saveGame != 0) {
        Gff4::BlockRef saveStruct;
        g_clientExoApp->saveGame->GetCampaignStruct(&saveStruct);
        if (saveStruct.a != 0) {
            std::wstring s1(resRef.ToCString());
            resRef.SetFromWString(saveStruct.GetStringById(0x42cc, &s1));
            std::wstring s2(name114);
            name114 = saveStruct.GetStringById(0x42cd, &s2);
            unsigned int tmp;
            Vec3 v;
            v.x = 0.0; v.y = 0.0; v.z = 0.0;
            pos150 = *(__m128*)&saveStruct.ReadVector3ById(0x42ce, &v);
            v.x = 1.0; v.y = 0.0; v.z = 0.0;
            pos160 = *(__m128*)&saveStruct.ReadVector3ById(0x42cf, &v);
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
            if (ec.a != 0 && journal != 0) journal->ReadFromSave(&ec);
            Gff4::BlockRef blocks[2];
            Gff4::BlockRef& f8 = blocks[1];
            f8.Gff4::BlockRef::BlockRef(saveStruct.GetStructField(0x418c));
            if (f8.a != 0 && worldMap != 0) worldMap->ReadFromSave(&f8);
            Gff4::BlockRef& f104 = blocks[0];
            f104.Gff4::BlockRef::BlockRef(saveStruct.GetStructField(0x41c8));
            if (f104.a != 0 && armyControl != 0) armyControl->ReadFromSave(&f104);
            tmp = 0;
            std::wstring str = saveStruct.GetStringById(0x3e8e, &tmp);
            if (((ECBase::ECString*)&str)->operator!=(&g_emptyString)) result = true;
            CAmbientDialogManager::Get()->ReadFromSave(&saveStruct);
        }
    }
    return result;
}



