#define _VECTOR_
#define _HASH_MAP_
namespace std {
template<class T> class vector { public: int pad[4]; vector(unsigned int); vector(const vector&); ~vector(); };
class wstring { public: int alloc; union { int buf[4]; wchar_t* ptr; } storage; unsigned int size; unsigned int capacity; wstring(); wstring(const wchar_t*); ~wstring(); };
}
#include "CGameObject.h"
#include "Messages/MessageObserver.h"
#include "Messages/IObservable.h"
// The shared IAttribute header incorrectly marks HasMember and GetMemberId pure.
namespace SmartData { class IAttribute { public:
virtual void* FindMember(unsigned int)=0; virtual ~IAttribute(); virtual int HasMember(unsigned int); virtual void AddMember(unsigned int,void*)=0; virtual void RemoveMember(unsigned int)=0; virtual unsigned char SetMemberName(void*,unsigned int)=0; virtual unsigned int GetMemberId(void*); virtual void* GetMemberName(unsigned int)=0; virtual void vf20()=0; virtual void NotifyObservers()=0; virtual void SetFromText(void*)=0; virtual void* GetTextInto(void*)=0; virtual void* GetText(void*)=0; virtual double GetNumber()=0; virtual int* GetTypeTag()=0; virtual bool SetFromAttribute(void*)=0; virtual int GetMemberCount(); virtual void* CreateMemberIterator(); virtual void vf48(); virtual void* GetOwner(); virtual void RefreshData(); }; }
#include "MapLocationConnection.h"
namespace ECBase { template<class T> class ECHashParams; template<class K,class V,class P> class ECHashMap; class ECString : public std::wstring { }; }

struct TlkString { int pad[10]; };
class LocString { public: int pad[2]; std::wstring text; int tail; LocString(); };
namespace Messages { class Observable : public IObservable { public: virtual ~Observable(); virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*); }; }
namespace SmartData {
class NamedMemberLookup;
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable { public: virtual void* FindMember(unsigned int); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int); virtual void* GetMemberName(unsigned int); virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*); virtual int GetMemberCount(); virtual void* CreateMemberIterator(); virtual void vf48(); virtual void* GetOwner(); virtual void RefreshData(); char pad[0x34]; };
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
#define ADD(label,member) { std::wstring s(L##label); void* data = s.storage.ptr; if (s.capacity < 8) data = s.storage.buf; unsigned int key = Crc32Wide(data, s.size); ((SmartData::IAttribute*)((char*)this + 0x34))->AddMember(key, &member); ((SmartData::IAttribute*)((char*)this + 0x34))->SetMemberName(&s,key); }
 ADD("Type",type) ADD("State",state) ADD("LastState",lastState) ADD("Name",name) ADD("Tooltip",tooltip) ADD("X",x) ADD("Y",y) ADD("Tag",tag) ADD("AreaTag",areaTag) ADD("WaypointOverride",waypointOverride) ADD("RecentlyActivated",recentlyActivated)
#undef ADD
}









