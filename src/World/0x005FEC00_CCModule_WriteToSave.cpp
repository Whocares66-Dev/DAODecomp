#include "CRules.h"  // verified class header (tools/adopt.py)
// Isolate the loading header's minimal string declaration from the constructor
// declarations used here, as in GameModeLoading::AcceptData.
#define std LoadingStateStd
#include "GameModeLoadingState.h"  // verified class header (tools/adopt.py)
#undef std
namespace std {
class wstring {
public:
    int allocator;
    union _Bxty { wchar_t buf[8]; wchar_t* ptr; } storage;
    int length, capacity;
    wstring(const char* s);
    wstring(const wstring& s);
    ~wstring();
};
}

#include "ResRef.h"

namespace Gff4 {
class BlockRef {
public:
    void* a;
    int b;
    int c;
    void SetInt32(unsigned int id, const int* value);
    void SetStringById(unsigned int id, const std::wstring* value);
    void SetVector3(unsigned int label, const float* value);
    BlockRef GetStructField(unsigned int id);
};
}






extern CRules* g_rules;
extern int g_timeBeforeDecay;

#include "CGameObject.h"
class CCArea : public CGameObject { public: char pad1C[0x180 - sizeof(CGameObject)]; std::wstring tag; };
class CCObject : public CGameObject {
public:
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual CCArea* GetArea();
    char pad1C[0x120 - sizeof(CGameObject)];
    float position[3]; int unk12C;
    float orientation[3];
};
class CCreature : public CCObject {};

class CCPlayer {
public:
    CCreature* GetControlledCreature();
};

class SaveGame {
public:
    void GetCampaignStruct(Gff4::BlockRef* outHandle);
};

class GroupHostility {
public:
    void SaveHostility(Gff4::BlockRef* saveStruct);
};

class ScriptVariableTable {
public:
    char pad0[0xd4];
    void WriteToSave(Gff4::BlockRef* saveStruct);
};

class Journal {
public:
    void WriteToSave(Gff4::BlockRef* saveStruct);
};

class WorldMap {
public:
    void WriteToSave(Gff4::BlockRef* saveStruct);
};

class ArmyControl {
public:
    void WriteToSave(Gff4::BlockRef* saveStruct);
};

class CAmbientDialogManager {
public:
    static CAmbientDialogManager* Get();
    void WriteToSave(Gff4::BlockRef* saveStruct);
};

class GameMode {};
class GameModeLoading : public GameMode {
public:
    char pad0[0x130];
    GameModeLoadingState* state;
};
class GameModeController {
public:
    char pad0[0x58];
    GameMode** modes;
    bool IsLoading();
};

class CSAreaList {
public:
    char pad0[0x68];
    ResRef resRef68;
    __forceinline ResRef GetResRef() { return resRef68; }
};

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
    char pad1[0x114 - 0xd4];
    GameModeController* gameModeController;
    char pad2[0x14c - 0x118];
    SaveGame* saveGame;
    char pad3[0x1b0 - 0x150];
    GroupHostility* groupHostility;
};
extern CClientExoApp* g_clientExoApp;

class CCModule : public CGameObject {
public:
    char pad0[0xd0 - sizeof(CGameObject)];
    ResRef resRef0d0;
    char pad1[0x114 - 0xd0 - 0x41];
    std::wstring wstr114;
    char pad2[0x150 - 0x114 - 0x1c];
    float vec150[3];
    char pad3[0x160 - 0x150 - 12];
    float vec160[3];
    char pad4[0x230 - 0x160 - 12];
    std::wstring name;
    char pad5[0x2cc - 0x230 - 0x1c];
    CSAreaList* areaList;
    char pad6[0x394 - 0x2d0];
    ScriptVariableTable variableTable;
    char pad7[0x48c - 0x468];
    WorldMap* worldMap;
    Journal* journal;
    ArmyControl* armyControl;
    void WriteToSave();
};

namespace {
struct __declspec(align(4)) StringStorage {
    wchar_t words[sizeof(std::wstring) / sizeof(wchar_t)];
};

// Both placement paths use the same two string addresses in opposite order.
// Keeping the writes inside construction gives each string its own unwind state.
struct SavePlacementString : private std::wstring {

    __forceinline SavePlacementString(const std::wstring& tag, std::wstring& areaName,
                                      Gff4::BlockRef& campaign, CCObject* obj)
        : std::wstring(tag)
    {
        GameModeController* controller = g_clientExoApp->gameModeController;
        if (controller != 0 && controller->IsLoading() == 1) {
            GameMode** modes = g_clientExoApp->gameModeController->modes;
            GameModeLoading* mode = (GameModeLoading*)modes[9];
            if (mode && mode->state && mode->state->saveKind == 3) {
                C2DASource* table = g_rules->gdaStore->FindTable(0x120);
                if (table != 0) {
                    table->GetStringByRowId(1, 0x64210c1b, &areaName);
                    table->GetStringByRowId(1, 0x4f978e51, this);
                }
            }
        }
        campaign.SetStringById(0x42cc, &areaName);
        campaign.SetStringById(0x42cd, this);
        campaign.SetVector3(0x42ce, obj->position);
        campaign.SetVector3(0x42cf, obj->orientation);
    }

    __forceinline SavePlacementString(CCModule& module, Gff4::BlockRef& campaign)
        : std::wstring(module.wstr114)
    {
        campaign.SetStringById(0x42cd, this);
        campaign.SetVector3(0x42ce, module.vec150);
        campaign.SetVector3(0x42cf, module.vec160);
    }

    __forceinline SavePlacementString(CCModule& module, Gff4::BlockRef& campaign,
                                      CCObject* obj, StringStorage& tagStorage)
        : std::wstring(module.areaList->GetResRef().ToCString())
    {
        CCArea* area = reinterpret_cast<CCArea*>(obj->GetArea()->vf08());
        reinterpret_cast<SavePlacementString*>(&tagStorage)->SavePlacementString::SavePlacementString(area->tag, *this, campaign, obj);
        reinterpret_cast<SavePlacementString*>(&tagStorage)->~SavePlacementString();
    }

    __forceinline SavePlacementString(CCModule& module, Gff4::BlockRef& campaign, StringStorage& tagStorage)
        : std::wstring(module.resRef0d0.ToCString())
    {
        campaign.SetStringById(0x42cc, this);
        reinterpret_cast<SavePlacementString*>(&tagStorage)->SavePlacementString::SavePlacementString(module, campaign);
        reinterpret_cast<SavePlacementString*>(&tagStorage)->~SavePlacementString();
    }
};

}

// FUNCTION: 0x005FEC00
void CCModule::WriteToSave()
{
    Gff4::BlockRef campaign;
    SaveGame* sg = g_clientExoApp->saveGame;
    sg->GetCampaignStruct(&campaign);
    if (campaign.a != 0) {
        CGameObject::SaveToStruct(&campaign);
        campaign.SetStringById(0x3e8e, &name);
        __declspec(align(4)) wchar_t areaStorage[sizeof(SavePlacementString) / sizeof(wchar_t)];
        StringStorage tagStorage;
        CCPlayer* player = g_clientExoApp->player;
        CCObject* obj = 0;
        if (areaList != 0 && player != 0 && player->GetControlledCreature() != 0)
            obj = reinterpret_cast<CCObject*>(player->GetControlledCreature()->vf10());
        if (obj != 0 && obj->GetArea() != 0) {
            reinterpret_cast<SavePlacementString*>(&areaStorage)->SavePlacementString::SavePlacementString(*this, campaign, obj, tagStorage);
            reinterpret_cast<SavePlacementString*>(&areaStorage)->~SavePlacementString();
        } else {
            reinterpret_cast<SavePlacementString*>(&tagStorage)->SavePlacementString::SavePlacementString(*this, campaign, reinterpret_cast<StringStorage&>(areaStorage));
            reinterpret_cast<SavePlacementString*>(&tagStorage)->~SavePlacementString();
        }
        int tmp = g_timeBeforeDecay;
        campaign.SetInt32(0x4073, &tmp);
        variableTable.WriteToSave(&campaign);
        Gff4::BlockRef blocks[3];
        Gff4::BlockRef& s98 = blocks[2];
        s98.Gff4::BlockRef::BlockRef(campaign.GetStructField(0x4078));
        if (s98.a != 0 && journal != 0)
            journal->WriteToSave(&s98);
        Gff4::BlockRef& sb0 = blocks[0];
        sb0.Gff4::BlockRef::BlockRef(campaign.GetStructField(0x418c));
        if (sb0.a != 0 && worldMap != 0)
            worldMap->WriteToSave(&sb0);
        Gff4::BlockRef& sa4 = blocks[1];
        sa4.Gff4::BlockRef::BlockRef(campaign.GetStructField(0x41c8));
        if (sa4.a != 0 && armyControl != 0)
            armyControl->WriteToSave(&sa4);
        g_clientExoApp->groupHostility->SaveHostility(&campaign);
        CAmbientDialogManager::Get()->WriteToSave(&campaign);
    }
}
