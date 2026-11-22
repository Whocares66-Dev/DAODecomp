#define _VECTOR_
namespace std { template<class T> class vector { public: vector(const vector&); ~vector(); int pad[4]; }; }
#include "Messages/MessageObserver.h"
#include "Messages/IObservable.h"
namespace Messages {
class Observable : public IObservable {
public:
 virtual ~Observable();
 virtual void AddObserver(void*);
 virtual void RemoveObserver(void*);
 virtual void NotifyObservers(void*);
};
}
// The shared IAttribute header incorrectly marks HasMember and GetMemberId pure;
// the SmartObject vtable inherits their concrete implementations.
namespace SmartData {
class IAttribute {
public:
 virtual void* FindMember(unsigned int) = 0;
 virtual ~IAttribute();
 virtual int HasMember(unsigned int);
 virtual void AddMember(unsigned int,void*) = 0;
 virtual void RemoveMember(unsigned int) = 0;
 virtual unsigned char SetMemberName(void*,unsigned int) = 0;
 virtual unsigned int GetMemberId(void*);
 virtual void* GetMemberName(unsigned int) = 0;
 virtual void vf20() = 0;
 virtual void NotifyObservers() = 0;
 virtual void SetFromText(void*) = 0;
 virtual void* GetTextInto(void*) = 0;
 virtual void* GetText(void*) = 0;
 virtual double GetNumber() = 0;
 virtual int* GetTypeTag() = 0;
 virtual bool SetFromAttribute(void*) = 0;
 virtual int GetMemberCount();
 virtual void* CreateMemberIterator();
 virtual void vf48();
 virtual void* GetOwner();
 virtual void RefreshData();
};
}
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
 virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); virtual void* GetOwner();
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
 char pad0[0x58 - 0x24];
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
