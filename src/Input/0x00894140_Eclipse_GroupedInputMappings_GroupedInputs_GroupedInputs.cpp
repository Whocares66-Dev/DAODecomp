#include <string.h>
#include "Messages/IObservable.h"
#include "Messages/MessageReceiver.h"
namespace Messages {
class Observer {
public:
 virtual void OnNotify(void*) = 0; virtual void OnNotifierDestroyed(void*); virtual ~Observer();
 int observed[4];
};
class Observable : public IObservable {
public:
 virtual ~Observable(); virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*);
};
}
namespace std {
template<class T> struct vector { int pad[4]; vector(unsigned int); ~vector(); };
}
namespace std {
struct wstring {
    int unk0;
    union { wchar_t buf[8]; wchar_t* ptr; };
    unsigned int size, res;
    wstring(const wchar_t*); wstring(); wstring(const wstring&); ~wstring();
    const wchar_t* c_str() const { const wchar_t* p = ptr; if (res < 8) p = buf; return p; }
};
}
namespace ECBase {
struct ECString {};
template<class K, class V, class P> struct ECHashMap {};
template<class K> struct ECHashParams {};
}
class LocString { public: void* GetText(); };
unsigned int Crc32Wide(const wchar_t*, int);
namespace Messages {
class MessageObserver : public MessageReceiver, public Observer {
public:
 virtual int* GetClassInfo(); virtual void* Clone(); virtual int RegisterClass(); virtual ~MessageObserver(); virtual void OnNotify(void*);
};
}
namespace SmartData {
class NoMemberLookup; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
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
 virtual void vf20() = 0; virtual void NotifyObservers() = 0; virtual void SetFromText(void*) = 0; virtual void* GetTextInto(void*) = 0; virtual void* GetText(void*) = 0; virtual double GetNumber() = 0; virtual int* GetTypeTag() = 0; virtual bool SetFromAttribute(void*) = 0;
 virtual int GetMemberCount(); virtual void* CreateMemberIterator(); virtual void vf48(); virtual void* GetOwner(); virtual void RefreshData();
};
template<class T,class L,class S,class N> class Attribute;
template<class T> class Attribute<T,NoMemberLookup,InternalStorage,ObserverNotification> : public IAttribute {
public:
 Attribute(const T&); Attribute(void*); Attribute(const std::wstring&); ~Attribute();
 virtual void* FindMember(unsigned int); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int); virtual void* GetMemberName(unsigned int);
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
 virtual void* FindMember(unsigned int); virtual ~Attribute(); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int); virtual void* GetMemberName(unsigned int);
 virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*);
 virtual int GetMemberCount(); virtual void* CreateMemberIterator(); virtual void vf48(); virtual void* GetOwner(); virtual void RefreshData();
 int pad[13];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
public:
 SmartObject(); virtual int* GetClassInfo(); virtual void* Clone(); virtual int RegisterClass(); virtual ~SmartObject(); virtual void* GetOwner();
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
// FUNCTION: 0x00894140
Eclipse::GroupedInputMappings::GroupedInputs::GroupedInputs(const std::wstring& p, LocString* text, bool valid, bool hidden)
 : field58(false), field68(false), field78(text->GetText()), fieldA0(std::wstring()), fieldC8(std::wstring()), firstKeyMappings(0), secondKeyMappings(0), anyMappingValid((memset(&keyWord0,0,4),memset(&keyWord1,0,4),valid)),hiddenFromIni(hidden),name(p),keysToSave(0)
{
 field78.SetValue(text->GetText());
 SmartData::IAttribute* attr = this;
 { std::wstring d(L"Description"); unsigned int crc=Crc32Wide(d.c_str(),d.size); attr->AddMember(crc,&field78); attr->SetMemberName(&d,crc); }
 { std::wstring d(L"PrimaryMappedKey"); unsigned int crc=Crc32Wide(d.c_str(),d.size); attr->AddMember(crc,&fieldA0); attr->SetMemberName(&d,crc); }
 { std::wstring d(L"SecondaryMappedKey"); unsigned int crc=Crc32Wide(d.c_str(),d.size); attr->AddMember(crc,&fieldC8); attr->SetMemberName(&d,crc); }
 { std::wstring d(L"RemappingPrimary"); unsigned int crc=Crc32Wide(d.c_str(),d.size); attr->AddMember(crc,&field58); attr->SetMemberName(&d,crc); }
 { std::wstring d(L"RemappingSecondary"); unsigned int crc=Crc32Wide(d.c_str(),d.size); attr->AddMember(crc,&field68); attr->SetMemberName(&d,crc); }
}
