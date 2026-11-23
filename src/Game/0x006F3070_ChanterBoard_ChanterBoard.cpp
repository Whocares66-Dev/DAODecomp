#define DAO_GFF_WSTRING_OPERATIONS
#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
// ECString supplies the actual standard string type used by LocString.
#define STDWSTRING_H
#include <LocString.h>
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#define DAO_IATTRIBUTE_INHERIT_MEMBER_LOOKUP
#include "SmartData/IAttribute.h"
#undef DAO_IATTRIBUTE_INHERIT_MEMBER_LOOKUP
#include "Messages/MessageReceiver.h"

class ChanterEntry;
namespace std { template<> class vector<ChanterEntry*, allocator<ChanterEntry*> > { public: vector(unsigned int); void _Tidy() throw(); ~vector() { _Tidy(); } int pad[4]; }; }
class TlkString {};
namespace ECBase { template<class T> class ECDynArray; template<class K,class V,class P> class ECHashMap {}; template<class K> class ECHashParams {}; }
namespace SmartData {
struct NoMemberLookup {}; struct IndexedPointerMemberLookup {}; struct NamedMemberLookup {}; struct InternalStorage {}; class ObserverNotification { public: virtual ~ObserverNotification(); };
template<class A,class B,class C,class D> class Attribute;
template<class A,class B,class C,class D> class Attribute { public: Attribute(const std::vector<ChanterEntry*>&); ~Attribute(); int pad[7]; };
template<> class Attribute<TlkString,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const LocString&); ~Attribute(); int pad[13]; };
template<> class Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const std::wstring&); ~Attribute(); int pad[1]; };

template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public ObserverNotification {
public:
 virtual void* FindMember(unsigned int);
 virtual void AddMember(unsigned int,void*);
 virtual void RemoveMember(unsigned int);
 virtual unsigned char SetMemberName(void*,unsigned int);
 virtual void* GetMemberName(unsigned int);
 virtual void vf20();
 virtual void NotifyObservers();
 virtual void SetFromText(void*);
 virtual void* GetTextInto(void*);
 virtual void* GetText(void*);
 virtual double GetNumber();
 virtual int* GetTypeTag();
 virtual bool SetFromAttribute(void*);
 virtual void* CreateMemberIterator();
 int pad[13];
};
}
namespace SmartData { typedef Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> HashAttribute; class SmartObject: public Messages::MessageObserver, public HashAttribute { public: SmartObject(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual int RegisterClass(); virtual ~SmartObject(); }; }
class ChanterBoard: public SmartData::SmartObject { public: ChanterBoard(); virtual ~ChanterBoard(); private: SmartData::Attribute<ECBase::ECDynArray<ChanterEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> field58; SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> field74; SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> fieldA8; };
// FUNCTION: 0x006F3070
ChanterBoard::ChanterBoard() : field58(std::vector<ChanterEntry*>(0)), field74(LocString()), fieldA8(std::wstring())
{
 SmartData::HashAttribute* p = this;
 { std::wstring name(L"ChanterEntries"); unsigned h=Crc32Wide((void*)name.c_str(),name.size()); p->AddMember(h,&field58); p->SetMemberName(&name,h); }
 { std::wstring name(L"Header"); unsigned h=Crc32Wide((void*)name.c_str(),name.size()); p->AddMember(h,&field74); p->SetMemberName(&name,h); }
 { std::wstring name(L"Texture"); unsigned h=Crc32Wide((void*)name.c_str(),name.size()); p->AddMember(h,&fieldA8); p->SetMemberName(&name,h); }
}
