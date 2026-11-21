namespace ECBase { struct ECString { int v; }; template<class T> class ECHashParams; template<class K,class V,class P> class ECHashMap; }
namespace std {
class wstring { public: wstring(const wchar_t*); ~wstring(); int pad0; union { wchar_t buf[8]; wchar_t* ptr; }; unsigned size, capacity; };
}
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
// FUNCTION: 0x0068D2A0
Response::Response(const void* text_ecstring,int icon):attrStr(text_ecstring),attrInt(icon) {
{ std::wstring s(L"Text"); unsigned key=Crc32Wide(s.capacity>=8?(void*)s.ptr:(void*)s.buf,s.size); SmartData::ObjectAttribute* self=this; self->AddMember(key,&attrStr); self->SetMemberName(&s,key); }
{ std::wstring s(L"Icon"); unsigned key=Crc32Wide(s.capacity>=8?(void*)s.ptr:(void*)s.buf,s.size); SmartData::ObjectAttribute* self=this; self->AddMember(key,&attrInt); self->SetMemberName(&s,key); }
}

