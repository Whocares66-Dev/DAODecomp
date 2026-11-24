#include "ECBase/ECString.h"
namespace ECBase { template<class T> class ECHashParams; template<class K,class V,class P> class ECHashMap; }
unsigned Crc32Wide(void*,int);
namespace Messages {
class MessageReceiver { public: virtual void* __cdecl GetClassInfo(); virtual void* Clone()=0; virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*)=0; virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver: public MessageReceiver, public Observer { public: virtual void* __cdecl GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~MessageObserver(); virtual void OnNotify(void*); };
class Observable { public: virtual ~Observable(); int unk4; };
}
namespace SmartData {
struct NoMemberLookup {}; struct NamedMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); virtual void HasMember(); };
template<class T,class L,class S,class N> class Attribute { public: int storage[10]; Attribute(const void*); ~Attribute(); };
template<> class Attribute<int,NoMemberLookup,InternalStorage,ObserverNotification> { public: int storage[10]; Attribute(const int&) throw(); ~Attribute() throw(); };
template<> class Attribute<ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >,NamedMemberLookup,InternalStorage,ObserverNotification>: public IAttribute, public Messages::Observable {
public: virtual void FindMember(); virtual ~Attribute(); virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned); int unkC[12];
};
typedef Attribute<ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >,NamedMemberLookup,InternalStorage,ObserverNotification> ObjectAttribute;
class SmartObject: public Messages::MessageObserver, public ObjectAttribute { public: SmartObject(); virtual void* __cdecl GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); virtual void* GetOwner(); };
}
class Response: public SmartData::SmartObject { public:
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrStr;
SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrInt;
Response(const void*,int); virtual ~Response();
};
// The member names: a literal passed straight to a const ECString& helper (AGENTS.md), hashed and named in place.
static __forceinline void AddNamedMember(SmartData::ObjectAttribute* self, const ECBase::ECString& s, void* attr) {
 unsigned key=Crc32Wide((void*)s.c_str(),s.size()); self->AddMember(key,attr); self->SetMemberName((void*)&s,key);
}
// FUNCTION: 0x0068D2A0
Response::Response(const void* text_ecstring,int icon):attrStr(text_ecstring),attrInt(icon) {
AddNamedMember(this, L"Text", &attrStr);
AddNamedMember(this, L"Icon", &attrInt);
}

