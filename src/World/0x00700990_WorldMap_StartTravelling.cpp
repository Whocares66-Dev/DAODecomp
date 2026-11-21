#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    unsigned int size() const { return pad[5]; }
};
}

struct MapObject;

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct PointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N> class Attribute {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void NotifyObservers();
    int pad[3];
    Attribute(const Attribute& other) throw();
    ~Attribute();
    T Get();
    __declspec(noinline) T* GetAddress_0xC() { return (T*)((char*)this+12); }
    T operator->() { return *GetAddress_0xC(); }
    __forceinline void BuildTravelPath(Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification>& idx, bool b, void* p);
};
}

class WorldMap {
public:
    char pad0[0x68];
    SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> primaryMap;
    char pad1[0xa8 - 0x78];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> guiTravelStatus;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> lastClickedPinIndex;
    std::wstring encounterArea;
    std::wstring encounterWaypoint;
    void ForScript_OpenPrimaryWorldMap();
    void StartTravelling(const std::wstring& area, const std::wstring& waypoint, void* startPin);
};

class MapObject {
public:
    void BuildTravelPath(unsigned int destIndex, bool buildPath, void* startPin);
};

class IGUISystem {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual unsigned char* ReturnZero_4(int screen);
};

class CClientExoApp {
public:
    char pad[0x158];
    IGUISystem* guiSystem;
};
extern CClientExoApp* g_clientExoApp;

template<class T, class L, class S, class N> __forceinline void SmartData::Attribute<T,L,S,N>::BuildTravelPath(Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification>& idx, bool b, void* p) { (*GetAddress_0xC())->BuildTravelPath(idx.Get(),b,p); }

// FUNCTION: 0x00700990
void WorldMap::StartTravelling(const std::wstring& area, const std::wstring& waypoint, void* startPin)
{
    encounterArea = area;
    encounterWaypoint = waypoint;
    bool buildPath = encounterArea.size() != 0 && encounterWaypoint.size() != 0;
    primaryMap.BuildTravelPath(lastClickedPinIndex, buildPath, startPin);
    primaryMap.NotifyObservers();
    unsigned int* st = guiTravelStatus.GetAddress_0xC();
    if (buildPath) {
        _ReadWriteBarrier();
        *st = 1;
    } else {
        *st = 2;
    }
    guiTravelStatus.NotifyObservers();
    IGUISystem* guiSystem = g_clientExoApp->guiSystem;
    unsigned char* ui = guiSystem->ReturnZero_4(0x10);
    if (ui[0xbc] == 0) {
        ForScript_OpenPrimaryWorldMap();
    }
}
