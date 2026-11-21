
namespace std {
template<class T> class vector { public: vector(unsigned int); ~vector() throw() { _Tidy(); } void _Tidy() throw(); union { int data[4]; char buf[16]; }; };
class wstring { public: wstring(const wchar_t*); ~wstring(); int unk; union { wchar_t* ptr; wchar_t buf[8]; }; unsigned int size, capacity; wchar_t* data() { wchar_t* p=ptr; if(capacity < 8) p=buf; return p; } };
}
unsigned int Crc32Wide(void*, int);
namespace ECBase { template<class K> struct ECHashParams {}; template<class K,class V,class P> struct ECHashMap {}; template<class T> struct ECDynArray {}; }
namespace SmartData {
struct NoMemberLookup {}; struct IndexedPointerMemberLookup {}; struct InternalStorage {}; struct ObserverNotification { virtual ~ObserverNotification(); }; struct NamedMemberLookup {}; struct TlkString {};
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); virtual void HasMember(); virtual void AddMember(unsigned int, void*); virtual void RemoveMember(); virtual void SetMemberName(std::wstring*, unsigned int); };

template<class T,class L,class S,class N,int Size> class Attribute : public IAttribute, public ObserverNotification { public: Attribute(const void*); ~Attribute(); virtual void FindMember(); virtual void AddMember(unsigned int, void*); virtual void RemoveMember(); virtual void SetMemberName(std::wstring*, unsigned int); int pad[(Size-8)/4]; };
template<> class Attribute<bool,NoMemberLookup,InternalStorage,ObserverNotification,0x10> { public: Attribute(const void*) throw(); ~Attribute(); int pad[4]; };
template<> class Attribute<int,NoMemberLookup,InternalStorage,ObserverNotification,0x10> { public: Attribute(const void*) throw(); ~Attribute(); int pad[4]; };

}
namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); virtual ~MessageObserver(); };
}
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification,0x3c> { public: SmartObject(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}
class CodexEntry;
typedef SmartData::Attribute<SmartData::TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification,0x34> NameAttr;
typedef SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification,0x10> BoolAttr;
typedef SmartData::Attribute<ECBase::ECDynArray<CodexEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification,0x1c> ListAttr;
typedef SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification,0x10> IntAttr;
class CodexGroup : public SmartData::SmartObject { public: CodexGroup(void*,int); virtual ~CodexGroup(); NameAttr name; BoolAttr updated; ListAttr codexList; IntAttr codexGroup; };
// FUNCTION: 0x006F2D20
CodexGroup::CodexGroup(void* n,int id) : name(n), updated((*(bool*)&n = false, &n)), codexList(&std::vector<void*>(0)), codexGroup(&id) {
 { std::wstring s(L"Name"); n=(void*)Crc32Wide(s.data(),s.size);  ((SmartData::IAttribute*)((char*)this+0x1c))->AddMember((unsigned int)n,&name); ((SmartData::IAttribute*)((char*)this+0x1c))->SetMemberName(&s,(unsigned int)n); }
 { std::wstring s(L"Updated"); unsigned int h=Crc32Wide(s.data(),s.size); ((SmartData::IAttribute*)((char*)this+0x1c))->AddMember(h,&updated); ((SmartData::IAttribute*)((char*)this+0x1c))->SetMemberName(&s,h); }
 { std::wstring s(L"CodexList"); unsigned int h=Crc32Wide(s.data(),s.size); ((SmartData::IAttribute*)((char*)this+0x1c))->AddMember(h,&codexList); ((SmartData::IAttribute*)((char*)this+0x1c))->SetMemberName(&s,h); }
 { std::wstring s(L"CodexGroup"); unsigned int h=Crc32Wide(s.data(),s.size); ((SmartData::IAttribute*)((char*)this+0x1c))->AddMember(h,&codexGroup); ((SmartData::IAttribute*)((char*)this+0x1c))->SetMemberName(&s,h); }
}
