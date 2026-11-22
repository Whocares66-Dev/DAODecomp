// The standalone headers carry alternate base and container declarations.
namespace StandaloneMessageHeaders {
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
}
#include "Messages/MessageObserver.h"

struct MapObject;
struct unk_ptr;

// These destructor specializations are supplied out of line by the game.
namespace std {
template<> basic_string<wchar_t>::~basic_string();
template<> void vector<void*>::_Tidy() throw();
struct WorldMapVectorCleanup : vector<void*> {
    using vector<void*>::_Tidy;
};
template<> __forceinline vector<MapObject*>::~vector() {
    ((WorldMapVectorCleanup*)this)->_Tidy();
}
}

namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
template<class T> class ECDynArray {
public:
    void DeleteAllVirtual(unsigned char freeStorage);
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
    virtual void GetOwner();
};
class AttributeSecond {
public:
    virtual void GetValue();
    int pad[2];
};
template<class T, class L, class S, class N> class Attribute : public AttributeCore, public AttributeSecond {
public:
    ~Attribute();
};

class IAttribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttributeSecond {
public:
    virtual ~SmartObject();
    char pad0[0x58 - 0x2c];
};
}

class WorldMap : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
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

// FUNCTION: 0x00701690
WorldMap::~WorldMap()
{
    ((ECBase::ECDynArray<unk_ptr>*)&maps)->DeleteAllVirtual(0);
}
