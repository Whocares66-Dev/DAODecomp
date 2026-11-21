namespace std { struct wstring { int unk0; union { wchar_t buf[8]; wchar_t* ptr; }; unsigned len, cap; wstring(); wstring(const wchar_t*); ~wstring(); const wchar_t* data() const { const wchar_t* p = ptr; if (cap < 8) p = buf; return p; } }; }
class LocString { public: int a,b; std::wstring text; int c; LocString(); };
struct TlkString {};
namespace ECBase { struct ECString {}; template<class K> struct ECHashParams {}; template<class K,class V,class P> struct ECHashMap {}; }
namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~MessageObserver(); virtual void OnNotify(void*); };
class Observable { public: virtual ~Observable(); virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*); };
}
namespace SmartData {
struct NoMemberLookup {}; struct NamedMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
class IAttribute { public: virtual void* FindMember(unsigned); virtual ~IAttribute(); virtual int HasMember(unsigned); virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned); };
template<class T,class L=NoMemberLookup,class S=InternalStorage,class N=ObserverNotification,int SZ=4> class Attribute { public: char data[SZ]; Attribute(const LocString&); Attribute(const bool&); Attribute(const std::wstring&); ~Attribute(); };
typedef ECBase::ECHashMap<unsigned, IAttribute*, ECBase::ECHashParams<unsigned> > Map;
template<> class Attribute<Map,NamedMemberLookup,InternalStorage,ObserverNotification,4> : public IAttribute, public Messages::Observable { public: char pad[0x34]; virtual void* FindMember(unsigned); virtual ~Attribute(); virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned); };
class SmartObject : public Messages::MessageObserver, public Attribute<Map,NamedMemberLookup,InternalStorage,ObserverNotification> { public: SmartObject(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); virtual void* GetOwner(); };
}
unsigned Crc32Wide(const wchar_t*, int);
class ChanterEntry : public SmartData::SmartObject { public: ChanterEntry(); virtual ~ChanterEntry(); SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification,0x34> name, journalText; SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification,0x10> accepted; SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification,0x28> plotRef; int acceptFlag; SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification,0x28> field_FC; };
// FUNCTION: 0x006ECC40
ChanterEntry::ChanterEntry() : name(LocString()), journalText(LocString()), accepted(false), plotRef(std::wstring()), field_FC(std::wstring()) {
 { std::wstring s(L"PlotName"); unsigned k = Crc32Wide(s.data(),s.len); ((SmartData::IAttribute*)this)->AddMember(k,&name); ((SmartData::IAttribute*)this)->SetMemberName(&s,k); }
 { std::wstring s(L"JournalText"); unsigned k = Crc32Wide(s.data(),s.len); ((SmartData::IAttribute*)this)->AddMember(k,&journalText); ((SmartData::IAttribute*)this)->SetMemberName(&s,k); }
 { std::wstring s(L"PlotResRef"); unsigned k = Crc32Wide(s.data(),s.len); ((SmartData::IAttribute*)this)->AddMember(k,&plotRef); ((SmartData::IAttribute*)this)->SetMemberName(&s,k); }
 { std::wstring s(L"Accepted"); unsigned k = Crc32Wide(s.data(),s.len); ((SmartData::IAttribute*)this)->AddMember(k,&accepted); ((SmartData::IAttribute*)this)->SetMemberName(&s,k); }
 acceptFlag=0;
}

