#define wstring VC8WideString
#include <vector>
#undef wstring
// The recovered Observable header embeds partial Observer and vector declarations.
// Isolate those dependencies from the full MessageObserver and STL declarations.
#include "Messages/Observable.h"
// These inherited slots have concrete implementations in the game.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#define _HASH_MAP_ // IAttribute uses no hash_map declarations.
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#define _VECTOR_ // Observable supplies the vector declaration used here.
#include "Messages/MessageObserver.h"
namespace std {
class wstring {
public:
 wstring(); wstring(const wchar_t*); ~wstring();
 const wchar_t* c_str() const { return cap >= 8 ? *(const wchar_t* const*)storage : (const wchar_t*)storage; }
 unsigned size() const { return sz; }
 int alloc; int storage[4]; unsigned sz, cap;
};
}
namespace ECBase {
class ECString;
template<class K> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}
namespace SmartData {
class NoMemberLookup; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute : public IAttribute {
public:
 Attribute(const T&) throw();
 ~Attribute() throw();
 virtual void* FindMember(unsigned int);
 virtual void AddMember(unsigned int,void*);
 virtual void RemoveMember(unsigned int);
 virtual unsigned char SetMemberName(void*,unsigned int);
 virtual void* GetMemberName(unsigned int);
 virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*);
 virtual void SetValue(T);
 int pad[3];
};
template<> class Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> : public IAttribute {
public:
 Attribute(void*);
 ~Attribute() throw();
 virtual void* FindMember(unsigned int);
 virtual void AddMember(unsigned int,void*);
 virtual void RemoveMember(unsigned int);
 virtual unsigned char SetMemberName(void*,unsigned int);
 virtual void* GetMemberName(unsigned int);
 virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*);
 virtual void SetValue(int);
 int pad[3];
};
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public:
 virtual void* FindMember(unsigned int);
 virtual ~Attribute();
 virtual void AddMember(unsigned int,void*);
 virtual void RemoveMember(unsigned int);
 virtual unsigned char SetMemberName(void*,unsigned int);
 virtual void* GetMemberName(unsigned int);
 virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*);
 virtual void* CreateMemberIterator();
};
typedef Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> SmartAttribute;
class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
 SmartObject();
 virtual Messages::ClassInfo* GetClassInfo(); virtual Messages::MessageObserver* Clone(); virtual int RegisterClass(); virtual ~SmartObject(); virtual void* GetOwner();
};
}
typedef SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> AttrInt;
typedef SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> AttrBool;
typedef SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> AttrStr;
unsigned int Crc32Wide(const wchar_t*,int);
class PRCContent : public SmartData::SmartObject {
public:
 PRCContent(); virtual ~PRCContent();
 static int s_nextId;
 char pad0[0x58 - sizeof(SmartData::SmartObject)];
 AttrInt a58,a68;
 AttrBool a78,a88,a98;
 AttrStr aA8;
};
// FUNCTION: 0x004A98E0
PRCContent::PRCContent() : a58(0), a68(0), a78(false), a88(false), a98(false), aA8(&std::wstring())
{
 SmartData::SmartAttribute* nm = this;
 { std::wstring name(L"UniqueId"); unsigned key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a58); nm->SetMemberName(&name,key); }
 { std::wstring name(L"DirtyFlags"); unsigned key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a68); nm->SetMemberName(&name,key); }
 { std::wstring name(L"DetailsViewed"); unsigned key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a78); nm->SetMemberName(&name,key); }
 { std::wstring name(L"BioWareContent"); unsigned key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a88); nm->SetMemberName(&name,key); }
 { std::wstring name(L"MeetsRequirements"); unsigned key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a98); nm->SetMemberName(&name,key); }
 { std::wstring name(L"GameVersion"); unsigned key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&aA8); nm->SetMemberName(&name,key); }
 a58.SetValue(s_nextId++);
 a68.SetValue(3);
 a78.SetValue(0);
}
