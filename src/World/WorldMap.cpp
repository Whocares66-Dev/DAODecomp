#include "WorldMap.h"
#include "MessageRegistry.h" // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h" // verified class header (tools/adopt.py)
#include "Messages/Observer.h" // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h" // verified class header (tools/adopt.py)
#include <string>
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "WorldMapClosedMessage.h"

inline Messages::Private::MessageHandler::MessageHandler() { }

struct MapObject;

class MapLocation
{
public:
    char pad[0x1cc];
    MapLocation(unsigned int ownerMapId);
    ~MapLocation();
};

class MapObject
{
public:
    void* FindPinByString(void* areaTag);
    void* PinAt(unsigned int index);
};

template <> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>& other);

template <> std::basic_string<wchar_t>::~basic_string();

struct MapObject;

struct unk_ptr;

void* operator new(unsigned int size);

// From src/World/0x006FFB20_WorldMap_IsTravelInProgress.cpp

// FUNCTION: 0x006FFB20
bool WorldMap::IsTravelInProgress()
{
    return transitionBegun;
}

// From src/World/0x00700150_WorldMap_GetGuiStatus.cpp
// FUNCTION: 0x00700150
int WorldMap::GetGuiStatus()
{
    return guiStatus.Get();
}

// From src/World/0x00701520_WorldMap_RegisterMessageHandlers.cpp
// FUNCTION: 0x00701520
void WorldMap::RegisterMessageHandlers()
{
    WorldMap* self = (WorldMap*)MessageRegistry::Get();
    self->RegisterHandler_WorldMapClosedMessage();
    self = (WorldMap*)MessageRegistry::Get();
    self->RegisterHandler_WorldMapPreTransitionMessage();
    self = (WorldMap*)MessageRegistry::Get();
    self->RegisterHandler_WorldMapSwapMapsMessage();
}

// From src/World/0x00701800_WorldMap_WorldMap_constWorldMap.cpp
// FUNCTION: 0x00701800
WorldMap::WorldMap(const WorldMap& other)
    : SmartData::SmartObject(other)
    , maps(other.maps)
    , primaryMap(other.primaryMap)
    , secondaryMap(other.secondaryMap)
    , fadeMap(other.fadeMap)
    , guiStatus(other.guiStatus)
    , guiTravelStatus(other.guiTravelStatus)
    , lastClickedPinIndex(other.lastClickedPinIndex)
    , encounterArea(other.encounterArea)
    , encounterWaypoint(other.encounterWaypoint)
    , transitionBegun(other.transitionBegun)
{
}

// From src/World/0x00701920_WorldMap_Clone.cpp
// FUNCTION: 0x00701920
SmartData::SmartObject* WorldMap::Clone()
{
    return new WorldMap(*this);
}

// From src/World/0x00700CA0_WorldMap_BeginTravelFromAreaTransition.cpp
// FUNCTION: 0x00700CA0
void WorldMap::BeginTravelFromAreaTransition(void* param_1, unsigned int param_2)
{
    void* fromLocation;
    void* toLocation;
    if (primaryMap.Get() != 0) {
        MapLocation loc(0xffffffff);
        fromLocation = primaryMap.Get()->FindPinByString(param_1);
        toLocation = primaryMap.Get()->PinAt(param_2);
        if (fromLocation == 0) {
            fromLocation = &loc;
        }
        if (toLocation != 0) {
            RaiseBeginTravelEvent(fromLocation, toLocation);
        }
    }
}

// From src/World/0x00700B10_WorldMap_RegisterHandler_WorldMapClosedMessage.cpp
namespace Messages
{
class MessageRegistry
{
public:
    void Register(void* ci, void* classInfo, void* handler);
};
}

namespace Registration
{
class WorldMap : public Messages::MessageReceiver, public Messages::Observer, public ::WorldMap
{
public:
    static void* StaticClassInfo();
    bool HandleMessage_WorldMapClosedMessage(const WorldMapClosedMessage& message);
    void RegisterHandler_WorldMapClosedMessage();
};
}

typedef Messages::Private::MemberFunctionMessageHandler<Registration::WorldMap, WorldMapClosedMessage,
    &Registration::WorldMap::HandleMessage_WorldMapClosedMessage>
    Handler;
template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::WorldMap::*Method)(const WorldMapClosedMessage&);
    Method method = &Registration::WorldMap::HandleMessage_WorldMapClosedMessage;
    *reinterpret_cast<Method*>(&handlerFn) = method;
}
extern int DAT_00c1d264;

// FUNCTION: 0x00700B10
void Registration::WorldMap::RegisterHandler_WorldMapClosedMessage()
{
    Handler* h = new Handler();
    if ((WorldMapClosedMessage::GetType::s_guard & 1) == 0) {
        WorldMapClosedMessage::GetType::s_guard |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        WorldMapClosedMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<Messages::MessageRegistry*>(this)->Register(
        StaticClassInfo(), &WorldMapClosedMessage::s_classInfo, h);
}
