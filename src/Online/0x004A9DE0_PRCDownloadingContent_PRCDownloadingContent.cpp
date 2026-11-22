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
 wstring(); wstring(const wchar_t*); ~wstring(); wstring& operator=(const wstring&);
 const wchar_t* c_str() const { return cap >= 8 ? *(const wchar_t* const*)storage : (const wchar_t*)storage; }
 unsigned size() const { return sz; }
 int alloc; int storage[4]; unsigned sz, cap;
};
}
namespace ECBase {
class ECString { public: ECString& operator=(const ECString&); ECString* Assign(const wchar_t*); };
template<class K> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}
namespace SmartData {
class NoMemberLookup; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute : public IAttribute {
public:
 __declspec(noalias) Attribute(const T&) throw();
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
 AttrStr aA8; char padEnd[0x18];
};

class Stub { public: void* GetAddress_0xC(); };
class PRCDownloadingContent : public PRCContent {
public:
 PRCDownloadingContent(ECBase::ECString*, int, int, int);
 virtual ~PRCDownloadingContent();
 AttrInt a0d0; AttrStr a0e0; int p0e0[6]; AttrInt a108, a118;
 AttrStr a128; int p128[6]; AttrStr a150; int p150[6]; AttrStr a178; int p178[6]; AttrStr a1a0; int p1a0[6]; AttrStr a1c8; int p1c8[6]; AttrStr a1f0; int p1f0[6]; AttrStr a218; int p218[6]; AttrInt a240,a250; char unk260;
};
// FUNCTION: 0x004A9DE0
PRCDownloadingContent::PRCDownloadingContent(ECBase::ECString* contentId, int status, int percent, int requestId)
 : a0d0(0), a0e0(&std::wstring()), a108(0), a118(0), a128(&std::wstring()), a150(&std::wstring()), a178(&std::wstring()), a1a0(&std::wstring()), a1c8(&std::wstring()), a1f0(&std::wstring()), a218(&std::wstring()), a240(0), a250(0)
{
 SmartData::SmartAttribute* nm = this; unsigned key;
 { std::wstring name(L"Name"); key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a0e0); nm->SetMemberName(&name,key); }
 { std::wstring name(L"Status"); key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a108); nm->SetMemberName(&name,key); }
 { std::wstring name(L"DownloadPercent"); key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a118); nm->SetMemberName(&name,key); }
 { std::wstring name(L"DADMRequestId"); key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a0d0); nm->SetMemberName(&name,key); }
 { std::wstring name(L"Image"); key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a128); nm->SetMemberName(&name,key); }
 { std::wstring name(L"Title"); key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a150); nm->SetMemberName(&name,key); }
 { std::wstring name(L"Rating"); key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a178); nm->SetMemberName(&name,key); }
 { std::wstring name(L"Publisher"); key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a1a0); nm->SetMemberName(&name,key); }
 { std::wstring name(L"ReleaseDate"); key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a1c8); nm->SetMemberName(&name,key); }
 { std::wstring name(L"Description"); key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a1f0); nm->SetMemberName(&name,key); }
 { std::wstring name(L"FileSize"); key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a218); nm->SetMemberName(&name,key); }
 { std::wstring name(L"DownloadFailCount"); key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a240); nm->SetMemberName(&name,key); }
 { std::wstring name(L"InstallFailCount"); key = Crc32Wide(name.c_str(),name.size()); nm->AddMember(key,&a250); nm->SetMemberName(&name,key); }
 a240.SetValue(0); a250.SetValue(0);
 *(std::wstring*)((Stub*)&a0e0)->GetAddress_0xC() = *(std::wstring*)contentId; a0e0.NotifyObservers();
 *(int*)((Stub*)&a108)->GetAddress_0xC() = status; a108.NotifyObservers();
 *(int*)((Stub*)&a118)->GetAddress_0xC() = percent; a118.NotifyObservers();
 a0d0.SetValue(requestId);
 ((ECBase::ECString*)((Stub*)&a128)->GetAddress_0xC())->Assign(L"Default_Missing"); a128.NotifyObservers();
 a150.SetValue((int)contentId);
 ((ECBase::ECString*)((Stub*)&a178)->GetAddress_0xC())->Assign(L"Rating Here"); a178.NotifyObservers();
 ((ECBase::ECString*)((Stub*)&a1a0)->GetAddress_0xC())->Assign(L"Publisher Here"); a1a0.NotifyObservers();
 ((ECBase::ECString*)((Stub*)&a1c8)->GetAddress_0xC())->Assign(L"ReleaseDate Here"); a1c8.NotifyObservers();
 ((ECBase::ECString*)((Stub*)&a1f0)->GetAddress_0xC())->Assign(L"Description Here"); a1f0.NotifyObservers();
 ((ECBase::ECString*)((Stub*)&a218)->GetAddress_0xC())->Assign(L"File Size Here"); a218.NotifyObservers();
 unk260 = 0;
}


