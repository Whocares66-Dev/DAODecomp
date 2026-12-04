#pragma once
#include "NoWinClassMacros.h"
// WorldMap: the world map state object (SmartData::SmartObject at +0; slots 0-4
// overridden: GetClassInfo 0x007017C0, Clone 0x00701920, RegisterClass
// 0x00701620, RegisterMessageHandlers 0x00701520, destructor 0x00701D10). 0x104
// bytes (data/structs.csv). The constructor 0x00701F70 registers the six
// attributes by name.
#include "SmartData/SmartObject.h"
#include "Messages/ClassInfo.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <string>
#include "MapObject.h"

class MapObject;
namespace Gff4
{
class BlockRef;
}
class WorldMapClosedMessage;
class WorldMapPreTransitionMessage;
class WorldMapSwapMapsMessage;

class WorldMap : public SmartData::SmartObject
{
  public:
    WorldMap();                                  // 0x00701F70
    WorldMap(const WorldMap &other);             // 0x00701800
    virtual Messages::ClassInfo *GetClassInfo(); // 0x007017C0
    virtual SmartData::SmartObject *Clone();     // 0x00701920
    virtual void RegisterClass();                // 0x00701620
    virtual void RegisterMessageHandlers();      // 0x00701520
    virtual ~WorldMap();                         // 0x00701690 (the slot 4 entry is 0x00701D10)

    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE()   // StaticClassInfo 0x006FFEE0
    void ForScript_ClosePrimaryWorldMap(); // 0x006FFFF0
    void ApplyLoadedMaps();                // 0x00701120
    void BeginTravelFromAreaTransition(void *param_1,
                                       unsigned int param_2);                               // 0x00700CA0
    MapObject *FindLoadedMapByName(ECBase::ECString *name);                                 // 0x00700F50
    MapObject *FindMapByName(const ECBase::ECString &name);                                 // 0x00700EB0
    void ForScript_OpenFadeMap();                                                           // 0x007000A0
    void ForScript_OpenPrimaryWorldMap();                                                   // 0x006FFF40
    void ForScript_SetWorldMapGuiStatus(int value);                                         // 0x006FFB00
    void ForScript_SetWorldMapPrimary(unsigned int id);                                     // 0x00700D80
    void ForScript_SetWorldMapSecondary(int id);                                            // 0x00700DB0
    void ForScript_WorldMapCompleteRandomEncounter();                                       // 0x00700A60
    int GetGuiStatus();                                                                     // 0x00700150
    int GetTravelState();                                                                   // 0x00700160
    bool HandleMessage_WorldMapClosedMessage(WorldMapClosedMessage *message);               // 0x00700610
    bool HandleMessage_WorldMapPreTransitionMessage(WorldMapPreTransitionMessage *message); // 0x00700B90
    bool HandleMessage_WorldMapSwapMapsMessage(WorldMapSwapMapsMessage *message);           // 0x00701240
    bool IsTravelInProgress();                                                              // 0x006FFB20
    void LoadMapResources();                                                                // 0x00701990
    void MergeLoadedMaps();                                                                 // 0x00701550
    void RaiseBeginTravelEvent(void *fromLocation,
                               void *toLocation);        // 0x007006F0
    void RaisePostTransitionEvent();                     // 0x007008D0
    void RaisePreTransitionEvent();                      // 0x00700830
    void ReadFromSave(Gff4::BlockRef *saveStruct);       // 0x00701250
    void RefreshPlayerPins();                            // 0x00700A90
    void RegisterHandler_WorldMapClosedMessage();        // 0x00700B10
    void RegisterHandler_WorldMapPreTransitionMessage(); // 0x007011C0
    void RegisterHandler_WorldMapSwapMapsMessage();      // 0x007014A0
    void ResolveMapConnections();                        // 0x00700E60
    void StartTravelling(const ECBase::ECString &area, const ECBase::ECString &waypoint,
                         void *startPin);         // 0x00700990
    void SwapMaps();                              // 0x00700E00
    void WriteToSave(Gff4::BlockRef *saveStruct); // 0x00700FE0

    ECBase::ECDynArray<MapObject *> maps;                                           // +0x58
    SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup> primaryMap;   // +0x68
    SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup> secondaryMap; // +0x78
    SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup> fadeMap;      // +0x88
    SmartData::Attribute<unsigned int> guiStatus;                                   // +0x98
    SmartData::Attribute<unsigned int> guiTravelStatus;                             // +0xA8
    SmartData::Attribute<unsigned int> lastClickedPinIndex;                         // +0xB8
    ECBase::ECString encounterArea;                                                 // +0xC8
    ECBase::ECString encounterWaypoint;                                             // +0xE4
    bool transitionBegun;                                                           // +0x100

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h).
  public:
    bool HandleMessage(const ::WorldMapClosedMessage &message);
    bool HandleMessage(const ::WorldMapPreTransitionMessage &message);
    bool HandleMessage(const ::WorldMapSwapMapsMessage &message);
};

typedef char WorldMap_size_0x104[sizeof(WorldMap) == 0x104 ? 1 : -1];
