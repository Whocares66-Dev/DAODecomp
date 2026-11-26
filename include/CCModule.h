#pragma once
#include "SmartData/Attribute.h"
#include "CGameObject.h"
#include "CResIFO.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Messages/ClassInfo.h"
#include <stddef.h>
#include <set>
#include <map>
#include <vector>
#include "Resources.h"
#include "ScriptVariableTable.h"
#include "ResRef.h"
#include "Gff4/ListReader.h"

class AreaListEntry;
class ArrivalPoint;
// One entry of CCModule's tag index (0x88 bytes; the library's CCModule::TagIndexEntry): SetNamedSlot 0x00602650 builds
// one on its stack (the tag's first 0x40 characters copied with their terminator into name[0x42], its second argument
// at +0x84) and inserts it; FindTagIndex 0x005FF370 binary-searches the names with wcscmp; RemoveAt 0x005FFEF0 steps 0x88.
class TagIndexEntry {
public:
    wchar_t name[0x42];  // +0x0
    int unk84;           // +0x84
};
class ArmyControl;
class EventListenerEntry;
class Journal;
class TutorialControl;
class WorldMap;
class CCArea;
class CSAreaList;
class CScriptEvent;
class ObjectTimer;
class CCModule : public CGameObject, public CResIFO {
    // bases at offsets: CGameObject +0x0, CResIFO +0x18
public:
    // One entry of the add-in area maps array (+0x2FC): 0x2C bytes (the vector's stride, _Copy_opt 0x00601C20 `add esi, 0x2C`).
    // No virtual functions. The copy constructor 0x00602DC0 copies a std::map<int, string> (0x006017D0, 0xC bytes) at +0, a
    // string (0x004C2510) at +0xC and a dword at +0x28.
    class AreaListEntry {
    public:
        AreaListEntry(const AreaListEntry& other);  // 0x00602DC0, ret 4

        std::map<int, ECBase::ECString> ids;  // +0x00 (the library names the copy std::map<int,std::wstring>::map, a pool string inside)
        ECBase::ECString name;                // +0x0C
        int unk28;                            // +0x28
    };
    virtual ~CCModule();  // slot 0, 0x00604380
    virtual int vf1C();
    virtual void GetDebugString(void* outString);
    // matched methods not in the vtable listing above (exact signatures)
    void CreateAreaList(ResRef* name);  // 0x005FE170
    CCArea* CurrentArea();  // 0x005FE470
    void DropAreaList();  // 0x005FE140
    void EventHandler(int type, int a2, void** p, int a4, int a5);  // 0x005FF850
    EventListenerEntry* FindEventListener(unsigned int eventId);  // 0x005FE8A0
    unsigned int FindTagIndex(const wchar_t* tag);  // 0x005FF370
    bool ForScript_DoAreaTransition(ArrivalPoint* arrival);  // 0x00600A40
    std::wstring ForScript_GetName();  // 0x0051B370
    int ForScript_GetObjectByTag(ECBase::ECString* tag, int offset);  // 0x005FF450
    bool ForScript_LinkAreaMiniMaps(const ECBase::ECString& a, const ECBase::ECString& b);  // 0x00602AF0: LINKAREAMINIMAPS 0x0065F7C0 passes two CVirtualMachine::StackPopString results
    std::vector<std::pair<std::wstring, std::wstring> > GetLinkAreaMiniMaps();  // 0x006825E0
    int GetObjectIdByTag(ECBase::ECString* tag, unsigned objectType, unsigned skip);  // 0x005FF580
    void GetObjectsInAreaByTag(ECBase::ECString* tag, int typeId, std::vector<unsigned int>* out);  // 0x00601860
    std::wstring* GetPartyPicker(std::wstring* out);  // 0x0062EE20
    int GetWaypointIdByTag(void* tag);  // 0x005FF890
    bool IsEventEnabled(unsigned int eventType);  // 0x005FFE90
    int LoadAreas();  // 0x005FE230
    int LoadModuleIFO();  // 0x00601E40
    int OnGameLoaded();  // 0x005FE900
    void OpenCampaignCif(const std::wstring& name);  // 0x00603090
    void PreloadCifResources(void* name);  // 0x00602780
    bool ReadFromSave();  // 0x005FF8B0
    void ReadRimTreesFromCifs(void* reader);  // 0x005FF100
    void ReadScriptVariablesFromCifs();  // 0x005FF010
    void ReleaseResources();  // 0x005FF740
    int RemoveNamedSlot(ECBase::ECString* volatile tag, unsigned objectId);  // 0x00600270
    void RestoreStateOnAreas();  // 0x005FE460
    void RunEventScript(CScriptEvent* ev, void* script, bool fire);  // 0x005FE840
    void RunEventScripts(void* event);  // 0x005FEB00
    void SetEventEnabled(int eventId, int bEnable);  // 0x00601610
    int SetNamedSlot(ECBase::ECString* a, int b);  // 0x00602650
    void SetSharedChar2DAName(ECBase::ECString name);  // 0x006523D0 (the 0x1C-byte string by value: ret 0x1C)
    void SetSharedCharAreaName(ECBase::ECString name);  // 0x00652370 (the 0x1C-byte string by value: ret 0x1C, matched src/World)
    void UnregisterEventListener(void* listener, int eventId);  // 0x005FFD50
    void RegisterEventListener(unsigned int listener, int eventType);  // 0x00601D00 (ret 8)
    int Update(float dt);  // 0x005FE800
    void UpdateAreaList();  // 0x005FE200
    void WriteToSave();  // 0x005FEC00
    // data members at their structs.csv offsets; the bytes between stay unkNNN until a function proves them
    unsigned char unkCC[0xA8];
    bool unk174;  // +0x174 (CCArea::LoadLayout 0x0067F290)
    unsigned char unk175[0x3];
    std::set<int> disabledEvents;  // +0x178
    unsigned char unk184[0x10];
    unsigned char flag194;  // +0x194
    unsigned char unk195[0x3];
    ECBase::ECDynArray<TagIndexEntry> tagIndex;  // +0x198
    unsigned char unk1A8[0x50];
    ECBase::ECString eventScriptName;  // +0x1F8 (ScriptCommand::HANDLEEVENT_STRING 0x00658A2D: ECString::operator= 0x004C2AB0 from it)
    unsigned char unk214[0x54];
    ECBase::ECDynArray<ECBase::ECString> extraEventScriptNames;  // +0x268
    unsigned char unk278[0x54];
    CSAreaList* areaList;  // +0x2CC
    unsigned char areaMap[0x2C];  // +0x2D0 (a WStringMap<void*>, type not declared yet)
    ECBase::ECDynArray<AreaListEntry> addInAreaMaps;  // +0x2FC
    unsigned char unk30C[0x20];
    ECBase::ECDynArray<Gff4::ListReader> unk32C;  // +0x32C: the array the module loads its GFF lists into
    unsigned char unk33C[0x4];
    std::vector<std::pair<std::wstring,std::wstring> > linkedMiniMaps;  // +0x340
    unsigned char unk350[0x38];
    CCArea* overrideArea;  // +0x388
    CScriptEvent* redirectedEvent;  // +0x38C
    CScriptEvent* currentEvent;  // +0x390
    ScriptVariableTable variableTable;  // +0x394
    unsigned char unk468[0x4];
    Resources res;  // +0x46C
    unsigned char unk470[0x18];
    ObjectTimer* timer;  // +0x488
    WorldMap* worldMap;  // +0x48C
    Journal* journal;  // +0x490
    ArmyControl* armyControl;  // +0x494
    TutorialControl* field_0x498;  // +0x498
    unsigned char unk49C[0x14];
};

typedef char CCModule_disabledEvents_at_0x178[offsetof(CCModule, disabledEvents) == 0x178 ? 1 : -1];
typedef char CCModule_flag194_at_0x194[offsetof(CCModule, flag194) == 0x194 ? 1 : -1];
typedef char CCModule_tagIndex_at_0x198[offsetof(CCModule, tagIndex) == 0x198 ? 1 : -1];
typedef char CCModule_eventScriptName_at_0x1F8[offsetof(CCModule, eventScriptName) == 0x1F8 ? 1 : -1];
typedef char CCModule_extraEventScriptNames_at_0x268[offsetof(CCModule, extraEventScriptNames) == 0x268 ? 1 : -1];
typedef char CCModule_areaList_at_0x2CC[offsetof(CCModule, areaList) == 0x2CC ? 1 : -1];
typedef char CCModule_areaMap_at_0x2D0[offsetof(CCModule, areaMap) == 0x2D0 ? 1 : -1];
typedef char CCModule_unk32C_at_0x32C[offsetof(CCModule, unk32C) == 0x32C ? 1 : -1];
typedef char CCModule_addInAreaMaps_at_0x2FC[offsetof(CCModule, addInAreaMaps) == 0x2FC ? 1 : -1];
typedef char CCModule_linkedMiniMaps_at_0x340[offsetof(CCModule, linkedMiniMaps) == 0x340 ? 1 : -1];
typedef char CCModule_overrideArea_at_0x388[offsetof(CCModule, overrideArea) == 0x388 ? 1 : -1];
typedef char CCModule_redirectedEvent_at_0x38C[offsetof(CCModule, redirectedEvent) == 0x38C ? 1 : -1];
typedef char CCModule_currentEvent_at_0x390[offsetof(CCModule, currentEvent) == 0x390 ? 1 : -1];
typedef char CCModule_variableTable_at_0x394[offsetof(CCModule, variableTable) == 0x394 ? 1 : -1];
typedef char CCModule_res_at_0x46C[offsetof(CCModule, res) == 0x46C ? 1 : -1];
typedef char CCModule_timer_at_0x488[offsetof(CCModule, timer) == 0x488 ? 1 : -1];
typedef char CCModule_worldMap_at_0x48C[offsetof(CCModule, worldMap) == 0x48C ? 1 : -1];
typedef char CCModule_journal_at_0x490[offsetof(CCModule, journal) == 0x490 ? 1 : -1];
typedef char CCModule_armyControl_at_0x494[offsetof(CCModule, armyControl) == 0x494 ? 1 : -1];
typedef char CCModule_field_0x498_at_0x498[offsetof(CCModule, field_0x498) == 0x498 ? 1 : -1];
typedef char CCModule_size_0x4B0[sizeof(CCModule) == 0x4B0 ? 1 : -1];
typedef char CCModule_AreaListEntry_size[sizeof(CCModule::AreaListEntry) == 0x2C ? 1 : -1];
