namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(const vector& other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

struct MapObject;
struct unk_ptr;

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
template<class T> class ECDynArray {
public:
    void DeleteAllVirtual(unsigned char freeStorage);
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    int pad;
};
class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    int pad[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
};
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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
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


