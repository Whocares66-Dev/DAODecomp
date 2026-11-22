#include <string.h>
#pragma inline_depth(0)
#define __forceinline __declspec(noinline)
#define throw(spec)
#include "ECBase/ECString.h"
#undef throw
#undef __forceinline

#undef GetClassInfo
#undef RegisterClass
// Observer.h carries a private vector implementation and a minimal observable.
#define vector ObserverVector
#define Observable ObserverObservable
#include "Messages/Observer.h"
#undef Observable
#undef vector
// MessageObserver.h carries its own observer base using the standard vector.
#define Observer MessageObserverBaseObserver
#include "Messages/MessageObserver.h"
#undef Observer
#include "SmartData/IAttribute.h"
// Observable.h carries its own observer and vector dependencies.
#define Observer ObservableObserver
#define vector ObservableVector
#include "Messages/Observable.h"
#undef vector
#undef Observer
namespace ECBase {
template<class K, class V, class P> struct ECHashMap {};
template<class K> struct ECHashParams {};
}
class LocString { public: void* GetText(); };
namespace SmartData {
class NoMemberLookup; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute;
template<class T> class Attribute<T,NoMemberLookup,InternalStorage,ObserverNotification> : public IAttribute {
public:
 Attribute(const T&); Attribute(void*); Attribute(const std::wstring&); ~Attribute();
 virtual int IAttribute::HasMember(unsigned int); virtual unsigned int IAttribute::GetMemberId(void*); virtual void* FindMember(unsigned int); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int); virtual void* GetMemberName(unsigned int);
 virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*);
 virtual void SetValue(void*);
 int pad[9];
};
template<> class Attribute<bool,NoMemberLookup,InternalStorage,ObserverNotification> {
public:
 Attribute(const bool&) throw(); ~Attribute(); int pad[4];
};
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public:
 virtual int IAttribute::HasMember(unsigned int); virtual unsigned int IAttribute::GetMemberId(void*); virtual void* FindMember(unsigned int); virtual ~Attribute(); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int); virtual void* GetMemberName(unsigned int);
 virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*);
 virtual int GetMemberCount(); virtual void* CreateMemberIterator(); virtual void vf48(); virtual void* GetOwner(); virtual void RefreshData();
 int pad[12];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
public:
 SmartObject(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); virtual void* GetOwner();
};
}
namespace Eclipse { namespace GroupedInputMappings {
struct Mapping { int pad[8]; };
}}
namespace Eclipse { namespace GroupedInputMappings {
class GroupedInputs : public SmartData::SmartObject {
public:
 GroupedInputs(const std::wstring&, LocString*, bool, bool); virtual ~GroupedInputs();
 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> field58, field68;
 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> field78, fieldA0, fieldC8;
 std::vector<Mapping> firstKeyMappings,secondKeyMappings;
 unsigned int keyWord0,keyWord1; bool anyMappingValid,hiddenFromIni; std::wstring name; unsigned int keysToSave;
};
}}
namespace std {
template<> vector<Eclipse::GroupedInputMappings::Mapping>::vector(unsigned int);
template<> vector<Eclipse::GroupedInputMappings::Mapping>::~vector();
}
// FUNCTION: 0x00894140
Eclipse::GroupedInputMappings::GroupedInputs::GroupedInputs(const std::wstring& p, LocString* text, bool valid, bool hidden)
 : field58(false), field68(false), field78(text->GetText()), fieldA0(std::wstring()), fieldC8(std::wstring()), firstKeyMappings(0), secondKeyMappings(0), anyMappingValid((memset(&keyWord0,0,4),memset(&keyWord1,0,4),valid)),hiddenFromIni(hidden),name(p),keysToSave(0)
{
 field78.SetValue(text->GetText());
 SmartData::IAttribute* attr = this;
 { std::wstring d(L"Description"); const wchar_t* chars = d.heap; if (d._Myres < 8) chars = d.buffer; unsigned int crc=Crc32Wide((void*)chars,d._Mysize); attr->AddMember(crc,&field78); attr->SetMemberName(&d,crc); }
 { std::wstring d(L"PrimaryMappedKey"); const wchar_t* chars = d.heap; if (d._Myres < 8) chars = d.buffer; unsigned int crc=Crc32Wide((void*)chars,d._Mysize); attr->AddMember(crc,&fieldA0); attr->SetMemberName(&d,crc); }
 { std::wstring d(L"SecondaryMappedKey"); const wchar_t* chars = d.heap; if (d._Myres < 8) chars = d.buffer; unsigned int crc=Crc32Wide((void*)chars,d._Mysize); attr->AddMember(crc,&fieldC8); attr->SetMemberName(&d,crc); }
 { std::wstring d(L"RemappingPrimary"); const wchar_t* chars = d.heap; if (d._Myres < 8) chars = d.buffer; unsigned int crc=Crc32Wide((void*)chars,d._Mysize); attr->AddMember(crc,&field58); attr->SetMemberName(&d,crc); }
 { std::wstring d(L"RemappingSecondary"); const wchar_t* chars = d.heap; if (d._Myres < 8) chars = d.buffer; unsigned int crc=Crc32Wide((void*)chars,d._Mysize); attr->AddMember(crc,&field68); attr->SetMemberName(&d,crc); }
}
