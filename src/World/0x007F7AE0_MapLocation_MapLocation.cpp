// Keep the published string operations out of line as in this translation unit.
#pragma optimize("", off)
#define __forceinline __declspec(noinline)
#include <windows.h>
#include <xstring>
#define throw(...)
#include "ECBase/ECString.h"
#undef throw
#undef __forceinline
#pragma optimize("", on)
#undef GetClassInfo
#undef RegisterClass
// These slots inherit the concrete defaults implemented by IAttribute.cpp.
#define HasMember(id) HasMember(id); static const int hasMemberPureMarker
#define GetMemberId(name) GetMemberId(name); static const int memberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "CGameObject.h"
#include "Messages/MessageObserver.h"
// Isolate legacy helper views from the STL and complete Observer hierarchy.
#define vector ObservableVector
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef vector
#include "MapLocationConnection.h"
namespace std {
template<> vector<MapLocationConnection>::vector(size_type);
template<> vector<MapLocationConnection>::~vector();
}
namespace ECBase { template<class T> class ECHashParams; template<class K,class V,class P> class ECHashMap; }

struct TlkString { int pad[10]; };
class LocString { public: int pad[2]; std::wstring text; int tail; LocString(); };
namespace SmartData {
class NamedMemberLookup;
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable { public: virtual void* FindMember(unsigned int); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int); virtual void* GetMemberName(unsigned int); virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*); virtual int GetMemberCount(); virtual void* CreateMemberIterator(); virtual void vf48(); virtual void* GetOwner(); virtual void RefreshData(); char pad[0x30]; };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: SmartObject(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void* GetOwner(); virtual ~SmartObject(); };
#define ATTR(T,ARG) template<> class Attribute<T,NoMemberLookup,InternalStorage,ObserverNotification> { public: virtual ~Attribute(); void* obs; void* observers; T value; Attribute(ARG) throw(); };
ATTR(int,const int&)
ATTR(float,const float&)
ATTR(bool,const bool&)
#undef ATTR
#define ATTR(T,ARG) template<> class Attribute<T,NoMemberLookup,InternalStorage,ObserverNotification> { public: virtual ~Attribute(); void* obs; void* observers; T value; Attribute(ARG); };
ATTR(TlkString,const LocString&)
ATTR(ECBase::ECString,const std::wstring&)
#undef ATTR
}
unsigned int Crc32Wide(void*, int);
class MapLocation : public CGameObject, public SmartData::SmartObject {
public:
 unsigned int ownerMapId;
 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> type;
 int terrain;
 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> state,lastState;
 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> x,y;
 SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> name,tooltip;
 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> tag,areaTag,waypointOverride;
 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> recentlyActivated;
 unsigned char activatedOnce;
 std::vector<MapLocationConnection> connections;
 MapLocation(unsigned int); virtual ~MapLocation(); virtual void SaveToStruct(void*);
};
// FUNCTION: 0x007F7AE0
MapLocation::MapLocation(unsigned int owner) : CGameObject(0x11, -1), ownerMapId(owner), type(0), terrain(0), state(0), lastState(0), x(0.0f), y(0.0f), name(LocString()), tooltip(LocString()), tag(std::wstring()), areaTag(std::wstring()), waypointOverride(std::wstring()), recentlyActivated(false), activatedOnce(0), connections(0) {
#define ADD(label,member) { std::wstring s(L##label); void* data = s.heap; if (s._Myres < 8) data = s.buffer; unsigned int key = Crc32Wide(data, s._Mysize); ((SmartData::IAttribute*)((char*)this + 0x34))->AddMember(key, &member); ((SmartData::IAttribute*)((char*)this + 0x34))->SetMemberName(&s,key); }
 ADD("Type",type) ADD("State",state) ADD("LastState",lastState) ADD("Name",name) ADD("Tooltip",tooltip) ADD("X",x) ADD("Y",y) ADD("Tag",tag) ADD("AreaTag",areaTag) ADD("WaypointOverride",waypointOverride) ADD("RecentlyActivated",recentlyActivated)
#undef ADD
}









