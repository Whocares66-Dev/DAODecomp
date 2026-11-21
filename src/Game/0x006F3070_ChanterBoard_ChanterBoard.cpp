
#include <LocString.h>
namespace std { template<class T> class vector { public: vector(unsigned int); void _Tidy() throw(); ~vector(){_Tidy();} int pad[4]; }; }
unsigned int Crc32Wide(void*, int);
class ChanterEntry;
class TlkString {};
namespace ECBase { class ECString {}; template<class T> class ECDynArray {}; template<class K,class V,class P> class ECHashMap {}; template<class K> class ECHashParams {}; }
namespace SmartData {
struct NoMemberLookup {}; struct IndexedPointerMemberLookup {}; struct NamedMemberLookup {}; struct InternalStorage {}; class ObserverNotification { public: virtual ~ObserverNotification(); }; class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); virtual void HasMember(); };
template<class A,class B,class C,class D> class Attribute;
template<class A,class B,class C,class D> class Attribute { public: Attribute(const std::vector<ChanterEntry*>&); ~Attribute(); int pad[7]; };
template<> class Attribute<TlkString,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const LocString&); ~Attribute(); int pad[13]; };
template<> class Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const std::wstring&); ~Attribute(); int pad[1]; };

template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public ObserverNotification { public: virtual void FindMember(); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(); virtual unsigned char SetMemberName(void*,unsigned int); int pad[13]; };
}
namespace Messages { class MessageReceiver { public: virtual void GetClassInfo(); virtual void* Clone()=0; virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int pad; }; class Observer { public: virtual void OnNotify(void*)=0; virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int pad[4]; }; class MessageObserver: public MessageReceiver,public Observer { public: virtual void GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~MessageObserver(); virtual void OnNotify(void*); }; }
namespace SmartData { typedef Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> HashAttribute; class SmartObject: public Messages::MessageObserver, public HashAttribute { public: SmartObject(); virtual void GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); }; }
class ChanterBoard: public SmartData::SmartObject { public: ChanterBoard(); virtual ~ChanterBoard(); private: SmartData::Attribute<ECBase::ECDynArray<ChanterEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> field58; SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> field74; SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> fieldA8; };
// FUNCTION: 0x006F3070
ChanterBoard::ChanterBoard() : field58(std::vector<ChanterEntry*>(0)), field74(LocString()), fieldA8(std::wstring())
{
 SmartData::HashAttribute* p = this;
 { std::wstring name(L"ChanterEntries"); unsigned h=Crc32Wide(name.c_str(),name.size); p->AddMember(h,&field58); p->SetMemberName(&name,h); }
 { std::wstring name(L"Header"); unsigned h=Crc32Wide(name.c_str(),name.size); p->AddMember(h,&field74); p->SetMemberName(&name,h); }
 { std::wstring name(L"Texture"); unsigned h=Crc32Wide(name.c_str(),name.size); p->AddMember(h,&fieldA8); p->SetMemberName(&name,h); }
}


