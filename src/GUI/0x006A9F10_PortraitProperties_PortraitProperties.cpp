#include <string>
#include <vector>
namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}
#include "Messages/MessageReceiver.h"
// These consolidated headers carry incompatible private dependency declarations.
#define MessageReceiver MessageObserverReceiver
#define Observer MessageObserverObserver
#include "Messages/MessageObserver.h"
#undef Observer
#undef MessageReceiver
#define std ObserverContainers
#define Observable ObserverObservable
#include "Messages/Observer.h"
#undef Observable
#undef std
#define std ObservableContainers
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std
#include "SmartData/IAttribute.h"
// The object attribute supplies these two concrete interface operations.
namespace PortraitDetail {
class IAttribute : public SmartData::IAttribute {
public:
    virtual int HasMember(unsigned int);
    virtual unsigned int GetMemberId(void*);
};
}
namespace ECBase { template<class K,class V,class P> class ECHashMap; template<class K> class ECHashParams; }
namespace SmartData {
class NoMemberLookup; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute : public PortraitDetail::IAttribute, public Messages::Observable { public: virtual void* FindMember(unsigned int); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int); virtual void* GetMemberName(unsigned int); virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*); virtual void* CreateMemberIterator(); virtual void Set(float); int observableData[12]; };
template<> class Attribute<float,NoMemberLookup,InternalStorage,ObserverNotification> : public IAttribute { public: Attribute(const float&); virtual ~Attribute(); virtual void* FindMember(unsigned int); virtual int HasMember(unsigned int); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int); virtual unsigned int GetMemberId(void*); virtual void* GetMemberName(unsigned int); virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*); virtual void Set(float); int pad[19]; };
typedef Attribute<ECBase::ECHashMap<unsigned, IAttribute*, ECBase::ECHashParams<unsigned> >,NamedMemberLookup,InternalStorage,ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute { public: SmartObject(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}
inline void* operator new(size_t, void** storage, int) { return storage; }
// Pointer storage preserves the original constructor's stack protection policy.
namespace PortraitDetail {
struct wstring {
    void* storage[sizeof(std::wstring) / sizeof(void*)];
    __forceinline wstring(const wchar_t* text) { new (storage, 0) std::wstring(text); }
    ~wstring() { value().~basic_string(); }
    std::wstring& value() { return *reinterpret_cast<std::wstring*>(storage); }
};
}
unsigned __cdecl Crc32Wide(const wchar_t*,int);
class PortraitProperties : public SmartData::SmartObject { public: PortraitProperties(); virtual ~PortraitProperties(); float unk58,unk5C,unk60,unk64,unk68; SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> field_6C; };
// FUNCTION: 0x006A9F10
PortraitProperties::PortraitProperties() : field_6C(0.0f) {
    SmartData::ObjectAttribute* base = static_cast<SmartData::ObjectAttribute*>(this);
    { PortraitDetail::wstring tag(L"PortraitTint"); unsigned h=Crc32Wide(tag.value().c_str(),tag.value().size()); base->AddMember(h,&field_6C); base->SetMemberName(&tag.value(),h); }
    unk58=0.0f; unk5C=0.0f; unk60=0.6f; unk64=0.0f; unk68=0.0f; field_6C.Set(0.0f); *(float*)((char*)&field_6C+0x10)=0.0f;
}
