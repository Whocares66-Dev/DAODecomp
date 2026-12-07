#pragma once
#include "SmartData/Attribute.h"
#include "CGameObject.h"
#include "CResIFO.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "WStringMap.h"
#include "Messages/ClassInfo.h"
#include <stddef.h>
#include <set>
#include <map>
#include <vector>
#include "Resources.h"
#include "ScriptVariableTable.h"
#include "CResRef.h"
#include "ResRef.h"
#include "ArrivalPoint.h"
#include "LocString.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"

// One entry of CCModule's tag index (0x88 bytes; the library's
// CCModule::TagIndexEntry): SetNamedSlot 0x00602650 builds one on its stack
// (the tag's first 0x40 characters copied with their terminator into
// name[0x42], its second argument at +0x84) and inserts it; FindTagIndex
// 0x005FF370 binary-searches the names with wcscmp; RemoveAt 0x005FFEF0 steps
// 0x88.
struct ModuleIdInfo
{
    char id[32];
    int creator;
    unsigned version;
};

class TagIndexEntry
{
  public:
    wchar_t name[0x42]; // +0x0
    int objectId;       // +0x84
};
class ArmyControl;
class Journal;
class TutorialControl;
class WorldMap;
class EventListener;
class CCArea;
class CSAreaList;
class CScriptEvent;
class ObjectTimer;
class CCModule : public CGameObject, public CResIFO
{
    // bases at offsets: CGameObject +0x0, CResIFO +0x18
  public:
    // One entry of the add-in area maps array (+0x2FC): 0x2C bytes (the vector's
    // stride, _Copy_opt 0x00601C20 `add esi, 0x2C`). No virtual functions. The
    // copy constructor 0x00602DC0 copies a std::map<ECString, int> (0x006017D0, 0xC
    // bytes) at +0, a string (0x004C2510) at +0xC and a dword at +0x28 — it is
    // WStringMap<int> directly (0x006043A0 constructs the resize temporary via
    // WStringMap<int>::WStringMap(0) without a derived-class wrapper).
    typedef WStringMap<int> AreaListEntry;
    CCModule(ECBase::ECString name); // 0x00604410
    virtual ~CCModule();             // slot 0, 0x00604380
    virtual CCModule *AsModule();
    virtual void GetDebugString(ECBase::ECString *outString);
    // matched methods not in the vtable listing above (exact signatures)
    void CreateAreaList(const ResRef *name);                               // 0x005FE170
    CCArea *CurrentArea();                                           // 0x005FE470
    void DropAreaList();                                             // 0x005FE140
    void EventHandler(int type, int a2, void *p, int a4, int a5);   // 0x005FF850
    EventListener *FindEventListener(unsigned int eventId);     // 0x005FE8A0
    unsigned int FindTagIndex(const wchar_t *tag);                   // 0x005FF370
    bool ForScript_DoAreaTransition(ArrivalPoint *arrival);          // 0x00600A40
    ECBase::ECString ForScript_GetName();                            // 0x0051B370
    int ForScript_GetObjectByTag(ECBase::ECString *tag, int offset); // 0x005FF450
    bool ForScript_LinkAreaMiniMaps(const ECBase::ECString &a,
                                    const ECBase::ECString &b); // 0x00602AF0: LINKAREAMINIMAPS 0x0065F7C0 passes two
                                                                // CVirtualMachine::StackPopString results
    Gff4::StructReader GetAreaRowByTag(ECBase::ECString tag);   // 0x00600BD0
    ECBase::ECDynArray<std::pair<ECBase::ECString, ECBase::ECString> > GetLinkAreaMiniMaps(); // 0x006825E0
    int GetObjectIdByTag(ECBase::ECString *tag, unsigned objectType,
                         unsigned skip); // 0x005FF580
    void GetObjectsInAreaByTag(ECBase::ECString *tag, CCArea *area,
                               std::vector<unsigned int> *out);     // 0x00601860
    ECBase::ECString GetPartyPicker();                              // 0x0062EE20
    int GetWaypointIdByTag(ECBase::ECString *tag);                              // 0x005FF890
    bool IsEventEnabled(unsigned int eventType);                    // 0x005FFE90
    int LoadAreas();                                                // 0x005FE230
    int LoadModuleIFO();                                            // 0x00601E40
    void LoadCampaignCif();                                         // 0x00604E30
    void ReadCifAreaLists();                                        // 0x006048B0
    int Load();                                                     // 0x00605430
    int OnGameLoaded();                                             // 0x005FE900
    void OpenCampaignCif(const ECBase::ECString &name);             // 0x00603090
    void PreloadCifResources(const ECBase::ECString *name);                           // 0x00602780
    bool ReadFromSave();                                            // 0x005FF8B0
    void ReadRimTreesFromCifs(Gff4::StructReader *reader);                        // 0x005FF100
    void ReadScriptVariablesFromCifs();                             // 0x005FF010
    void ReleaseResources();                                        // 0x005FF740
    int RemoveNamedSlot(ECBase::ECString *tag, unsigned objectId);  // 0x00600270
    void RestoreStateOnAreas();                                     // 0x005FE460
    void RunEventScript(CScriptEvent *ev, ECBase::ECString *script, bool fire); // 0x005FE840
    void RunEventScripts(CScriptEvent *event);                              // 0x005FEB00
    void SetEventEnabled(int eventId, int bEnable);                 // 0x00601610
    int SetNamedSlot(ECBase::ECString *a, int b);                   // 0x00602650
    void SetSharedChar2DAName(ECBase::ECString name);               // 0x006523D0 (the 0x1C-byte
                                                                    // string by value: ret 0x1C)
    void SetSharedCharAreaName(ECBase::ECString name);              // 0x00652370 (the 0x1C-byte string by value: ret
                                                                    // 0x1C, matched src/World)
    void UnregisterEventListener(void *listener, int eventId);      // 0x005FFD50
    void RegisterEventListener(unsigned int listener,
                               int eventType); // 0x00601D00 (ret 8)
    int Update(float dt);                      // 0x005FE800
    void UpdateAreaList();                     // 0x005FE200
    void WriteToSave();                        // 0x005FEC00
    // data members at their structs.csv offsets; the bytes between stay unkNNN
    // until a function proves them
    ArrivalPoint arrival; // +0xD0 (aligned to 16 after CResIFO ending at +0xCC)
    int unk170;           // +0x170 (CCModule::Load 0x0060584C)
    bool hasCampaignCif;  // +0x174 (CCArea::LoadLayout 0x0067F290)
    unsigned char unk175[0x3];
    std::set<int> disabledEvents;                            // +0x178
    ECBase::ECDynArray<EventListener *> eventListeners; // +0x184
    unsigned char flag194;                                   // +0x194
    unsigned char unk195;                                    // +0x195
    unsigned char xpScale;                                   // +0x196
    unsigned char pad197;
    ECBase::ECDynArray<TagIndexEntry> tagIndex; // +0x198
    LocString loc1;                             // +0x1A8
    LocString loc2;                             // +0x1D0
    ECBase::ECString eventScriptName;           // +0x1F8 (ScriptCommand::HANDLEEVENT_STRING 0x00658A2D:
                                                // ECString::operator= 0x004C2AB0 from it)
    ECBase::ECString clientEventScriptName;     // +0x214
    ECBase::ECString name;                      // +0x230 (CCModule::Load 0x00605552, ForScript_GetName 0x0051B370)
    ECBase::ECString tag;                       // +0x24C
    ECBase::ECDynArray<ECBase::ECString> extraEventScriptNames; // +0x268
    ECBase::ECDynArray<ECBase::ECString> unk278;                // +0x278
    ResRef startMovie;                                          // +0x288
    unsigned char pad2C9[3];
    CSAreaList *areaList;                            // +0x2CC
    WStringMap<int> areaMap;                         // +0x2D0
    ECBase::ECDynArray<AreaListEntry> addInAreaMaps; // +0x2FC
    Gff4::StructReader unk30C;                       // +0x30C
    Gff4::ListReader areaListReader;                 // +0x31C
    ECBase::ECDynArray<Gff4::ListReader> unk32C;     // +0x32C: the array the module loads its GFF lists into
    int unk33C;                                      // +0x33C
    ECBase::ECDynArray<std::pair<ECBase::ECString, ECBase::ECString> > linkedMiniMaps; // +0x340
    ECBase::ECString sharedCharAreaName; // +0x350 (CCModule::Load 0x006057DF)
    ECBase::ECString partyPicker;        // +0x36C (CCModule::Load 0x006057FD)
    CCArea *overrideArea;                // +0x388
    CScriptEvent *redirectedEvent;       // +0x38C
    CScriptEvent *currentEvent;          // +0x390
    ScriptVariableTable variableTable;   // +0x394
    ModuleIdInfo *idInfo;                // +0x468
    Resources res;                       // +0x46C
    ECBase::ECDynArray<Resources> cifs;  // +0x470 (CCModule::Load 0x006054C0)
    int unk480;                          // +0x480
    int unk484;                          // +0x484
    ObjectTimer *timer;                  // +0x488
    WorldMap *worldMap;                  // +0x48C
    Journal *journal;                    // +0x490
    ArmyControl *armyControl;            // +0x494
    TutorialControl *field_0x498;        // +0x498
    unsigned char levelLoaded;           // +0x49C (CCModule::Load 0x006054A0)
    unsigned char pad49D[3];
    unsigned long loadTickCount; // +0x4A0 (CCModule::Load 0x00605861)
    unsigned char unk4A4[0xC];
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

// Free functions defined in CCModule.cpp, declared here once for all users.
namespace ECResMan
{
void ReloadChangedResources(bool);
} // namespace ECResMan
