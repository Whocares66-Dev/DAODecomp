#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>& other);
template<> std::basic_string<wchar_t>::~basic_string();

struct MapObject;
struct unk_ptr;

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};

}

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct PointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

class AttributeCore {
public:
    virtual void FindMember();
};
class AttributeSecond {
public:
    virtual void GetValue();
    int pad[2];
};
template<class T, class L, class S, class N> class Attribute : public AttributeCore, public AttributeSecond {
public:
    Attribute(const Attribute& other) throw();
    ~Attribute();
};

class IAttribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public AttributeCore, public AttributeSecond {
public:
    virtual void FindMember();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject(const SmartObject& other);
    virtual ~SmartObject();
    char pad0[0x58 - 0x2c];
};
}

class WorldMap : public SmartData::SmartObject {
public:
    WorldMap(const WorldMap& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~WorldMap();
    std::vector<MapObject*> maps;
    SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> primaryMap;
    SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> secondaryMap;
    SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fadeMap;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> guiStatus;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> guiTravelStatus;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> lastClickedPinIndex;
    std::wstring encounterArea;
    std::wstring encounterWaypoint;
    unsigned char transitionBegun;
};

// FUNCTION: 0x00701800
WorldMap::WorldMap(const WorldMap& other)
    : SmartData::SmartObject(other),
      maps(other.maps),
      primaryMap(other.primaryMap),
      secondaryMap(other.secondaryMap),
      fadeMap(other.fadeMap),
      guiStatus(other.guiStatus),
      guiTravelStatus(other.guiTravelStatus),
      lastClickedPinIndex(other.lastClickedPinIndex),
      encounterArea(other.encounterArea),
      encounterWaypoint(other.encounterWaypoint),
      transitionBegun(other.transitionBegun)
{
}




