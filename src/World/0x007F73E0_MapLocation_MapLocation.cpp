// Candidate for 0x007F73E0 MapLocation::~MapLocation.

#include "MapLocationConnection.h"  // verified class header (tools/adopt.py)
namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {
class IAttribute; class NoMemberLookup; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class L = NoMemberLookup, class S = InternalStorage, class N = ObserverNotification> class Attribute {
public:
    virtual void vf00();
    T Get();
    void* observableVftable;
    void* observers;
    T value;
    ~Attribute();
};
}

namespace ECBase {
class ECString {
public:
    int pad[7];
};
}

struct TlkString {
    int pad[10];
};



namespace std {
template<class T> class vector {
public:
    int pad[4];
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class CCModule {
public:
    void RemoveNamedSlot(void* name, int id);
};

class CGameObjectArray {
public:
    bool RemoveObject(unsigned int id);
};

class CClientExoApp {
public:
    CCModule* GetModule();
    char pad0[0xcc];
    CGameObjectArray* objects;
};

extern CClientExoApp* g_clientExoApp;

class CGameObject {
public:
    virtual ~CGameObject();
    SmartData::Attribute<int> field4;
    int pad14;
};

namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    int pad;
};
}

namespace Messages {
class MessageObserver {
public:
    virtual void OnNotify(void* message);
    int pad[4];
};
}

namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
};
}

class Base38 {
public:
    virtual void vf00();
};

class MapLocation : public CGameObject, public SmartData::SmartObject, public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public Base38 {
public:
    char pad0[0x74 - 0x3c];
    SmartData::Attribute<int> type;
    int terrain;
    SmartData::Attribute<int> state;
    SmartData::Attribute<int> lastState;
    SmartData::Attribute<float> x;
    SmartData::Attribute<float> y;
    SmartData::Attribute<TlkString> name;
    SmartData::Attribute<TlkString> tooltip;
    SmartData::Attribute<ECBase::ECString> tag;
    SmartData::Attribute<ECBase::ECString> areaTag;
    SmartData::Attribute<ECBase::ECString> waypointOverride;
    SmartData::Attribute<bool> recentlyActivated;
    unsigned char activatedOnce;
    char pad1[3];
    std::vector<MapLocationConnection> connections;
    virtual ~MapLocation();
};

// FUNCTION: 0x007F73E0
MapLocation::~MapLocation()
{
    int id = field4.Get();
    g_clientExoApp->GetModule()->RemoveNamedSlot(((Stub*)&this->tag)->GetAddress_0xC(), id);
    CGameObjectArray* arr = g_clientExoApp->objects;
    arr->RemoveObject(field4.Get());
}
