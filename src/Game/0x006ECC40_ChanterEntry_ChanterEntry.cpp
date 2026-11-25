#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"
#undef GetClassInfo
#undef RegisterClass
// The message implementation headers have distinct private views of their
// dependencies. Keep the incomplete views separate from the complete types.
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observable.h"
#include "Messages/MessageObserver.h"

// Integer storage preserves the original local/EH stack grouping without adding
// a GS buffer cookie. Construct and destroy the real ECString in that storage.
class LocalString {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
public:
    __forceinline ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(storage); }
    __forceinline LocalString(const wchar_t* s) { value().ECString::ECString(s); }
    __forceinline ~LocalString() { value().~ECString(); }
};
class LocString { public: int a,b; LocalString text; int c; LocString(); };
struct TlkString {};
namespace ECBase { template<class K> struct ECHashParams {}; template<class K,class V,class P> struct ECHashMap {}; }
namespace SmartData {
struct NoMemberLookup {}; struct NamedMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T> struct AttributeSize;
template<> struct AttributeSize<TlkString> { enum { value = 0x34 }; };
template<> struct AttributeSize<bool> { enum { value = 0x10 }; };
template<> struct AttributeSize<ECBase::ECString> { enum { value = 0x28 }; };
template<class T,class L=NoMemberLookup,class S=InternalStorage,class N=ObserverNotification> class Attribute { public: char data[AttributeSize<T>::value]; Attribute(const LocString&); Attribute(const bool&); Attribute(const ECBase::ECString&); ~Attribute(); };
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
class SmartObject : public Messages::MessageObserver, public Attribute<Map,NamedMemberLookup,InternalStorage,ObserverNotification> { public: SmartObject(); virtual Messages::ClassInfo* GetClassInfo(); virtual Messages::MessageObserver* Clone(); virtual int RegisterClass(); virtual ~SmartObject(); virtual void* GetOwner(); };
}
class ChanterEntry : public SmartData::SmartObject { public: ChanterEntry(); virtual ~ChanterEntry(); SmartData::Attribute<TlkString> name, journalText; SmartData::Attribute<bool> accepted; SmartData::Attribute<ECBase::ECString> plotRef; int acceptFlag; SmartData::Attribute<ECBase::ECString> field_FC; };
// FUNCTION: 0x006ECC40
ChanterEntry::ChanterEntry() : name(LocString()), journalText(LocString()), accepted(false), plotRef(ECBase::ECString()), field_FC(ECBase::ECString()) {
#define REGISTER_MEMBER(label, member) { \
    LocalString local(label); ECBase::ECString& s = local.value(); \
    const wchar_t* p = s.c_str(); \
    unsigned k = Crc32Wide(const_cast<wchar_t*>(p),s.size()); \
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
