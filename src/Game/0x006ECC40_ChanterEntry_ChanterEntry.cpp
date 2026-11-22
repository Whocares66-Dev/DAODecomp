#pragma optimize("", off)
#define __forceinline __declspec(noinline) inline
// Keep string destruction potentially throwing, as in the matched caller ABI.
#define throw(...)
#include "ECBase/ECString.h"
#undef throw
#undef __forceinline
#pragma optimize("", on)
#include "SmartData/IAttribute.h"
#undef GetClassInfo
#undef RegisterClass
// The message implementation headers have distinct private views of their
// dependencies. Keep the incomplete views separate from the complete types.
namespace ObserverABI {
#include "Messages/Observer.h"
}
namespace ReceiverABI {
#include "Messages/MessageReceiver.h"
}
#define std ObservableContainers
#define Observer ObservableObserverView
#include "Messages/Observable.h"
#undef Observer
#undef std
#include "Messages/MessageObserver.h"
typedef char ObserverLayoutCheck[sizeof(Messages::Observer) == sizeof(ObserverABI::Messages::Observer) ? 1 : -1];
typedef char ReceiverLayoutCheck[sizeof(Messages::MessageReceiver) == sizeof(ReceiverABI::Messages::MessageReceiver) ? 1 : -1];

class LocString { public: int a,b; ECBase::ECString text; int c; LocString(); };
struct TlkString {};
namespace ECBase { template<class K> struct ECHashParams {}; template<class K,class V,class P> struct ECHashMap {}; }
namespace SmartData {
struct NoMemberLookup {}; struct NamedMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T> struct AttributeSize;
template<> struct AttributeSize<TlkString> { enum { value = 0x34 }; };
template<> struct AttributeSize<bool> { enum { value = 0x10 }; };
template<> struct AttributeSize<ECBase::ECString> { enum { value = 0x28 }; };
template<class T,class L=NoMemberLookup,class S=InternalStorage,class N=ObserverNotification> class Attribute { public: char data[AttributeSize<T>::value]; Attribute(const LocString&); Attribute(const bool&); Attribute(const std::wstring&); ~Attribute(); };
typedef ECBase::ECHashMap<unsigned, IAttribute*, ECBase::ECHashParams<unsigned> > Map;
template<> class Attribute<Map,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    char pad[0x30];
    virtual void* FindMember(unsigned);
    virtual ~Attribute();
    virtual int IAttribute::HasMember(unsigned id);
    virtual void AddMember(unsigned,void*);
    virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(void*,unsigned);
    virtual unsigned IAttribute::GetMemberId(void*);
    virtual void* GetMemberName(unsigned);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual void* CreateMemberIterator();
};
class SmartObject : public Messages::MessageObserver, public Attribute<Map,NamedMemberLookup,InternalStorage,ObserverNotification> { public: SmartObject(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); virtual void* GetOwner(); };
}
class ChanterEntry : public SmartData::SmartObject { public: ChanterEntry(); virtual ~ChanterEntry(); SmartData::Attribute<TlkString> name, journalText; SmartData::Attribute<bool> accepted; SmartData::Attribute<ECBase::ECString> plotRef; int acceptFlag; SmartData::Attribute<ECBase::ECString> field_FC; };
#pragma inline_depth(1)
// FUNCTION: 0x006ECC40
ChanterEntry::ChanterEntry() : name(LocString()), journalText(LocString()), accepted(false), plotRef(std::wstring()), field_FC(std::wstring()) {
#define REGISTER_MEMBER(label, member) { \
    std::wstring s(label); \
    wchar_t* p = s.heap; if (s._Myres < 8) p = s.buffer; \
    unsigned k = Crc32Wide(p,s._Mysize); \
    static_cast<SmartData::IAttribute*>(this)->AddMember(k,&member); \
    static_cast<SmartData::IAttribute*>(this)->SetMemberName(&s,k); \
 }
 REGISTER_MEMBER(L"PlotName", name)
 REGISTER_MEMBER(L"JournalText", journalText)
 REGISTER_MEMBER(L"PlotResRef", plotRef)
 REGISTER_MEMBER(L"Accepted", accepted)
#undef REGISTER_MEMBER
 acceptFlag=0;
}
