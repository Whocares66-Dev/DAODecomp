#include <string>
namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}
// These standalone headers overlap declarations provided by MessageObserver.h.
namespace StandaloneObserverHeader {
#include "Messages/Observer.h"
}
namespace StandaloneReceiverHeader {
#include "Messages/MessageReceiver.h"
}
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// Pointer storage preserves the original stack-cookie classification while the
// constructed object and its operations use the standard string declaration.
struct StringPlacement {};
__forceinline void* operator new(size_t, StringPlacement, void* storage) throw() { return storage; }
class WideStringStorage {
    void* storage[sizeof(std::wstring) / sizeof(void*)];
public:
    __forceinline WideStringStorage(const wchar_t* text) { new (StringPlacement(), storage) std::wstring(text); }
    __forceinline ~WideStringStorage() { value().~basic_string(); }
    __forceinline std::wstring& value() { return *reinterpret_cast<std::wstring*>(storage); }
};

unsigned int __cdecl Crc32Wide(void* data, int length);

namespace ECBase {
template<class K, class V, class P> struct ECHashMap {};
template<class K> struct ECHashParams {};
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
struct NamedMemberLookup {};

template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const T& value) throw();
    ~Attribute();
    int unk[4];
};

typedef ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > HashMapT;

namespace ConcreteAttributeBase {
class IAttribute : public SmartData::IAttribute {
public:
    virtual int HasMember(unsigned int id);
    virtual unsigned int GetMemberId(void* name);
};
}

template<>
class Attribute<HashMapT, NamedMemberLookup, InternalStorage, ObserverNotification> : public ConcreteAttributeBase::IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
typedef Attribute<HashMapT, NamedMemberLookup, InternalStorage, ObserverNotification> HashAttrA;

class HashAttrB {
public:
    virtual ~HashAttrB();
    int unk4;
};

class HashAttr : public HashAttrA, public HashAttrB {
public:
    ~HashAttr();
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public HashAttr {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    
    int pad[12];
};
}

class EffectGUIInfo : public SmartData::SmartObject {
public:
    EffectGUIInfo();
    virtual ~EffectGUIInfo();
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a58;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a68;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a78;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a88;
};

// FUNCTION: 0x006A99F0
EffectGUIInfo::EffectGUIInfo() : a58(0u), a68(0.0f), a78(0), a88(false)
{
    SmartData::HashAttrA* attrs = this;
    {
        WideStringStorage s(L"AbilityID");
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(s.value().c_str()), s.value().size());
        attrs->AddMember(key, &a58);
        attrs->SetMemberName(&s.value(), key);
    }
    {
        WideStringStorage s(L"RemainingPercent");
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(s.value().c_str()), s.value().size());
        attrs->AddMember(key, &a68);
        attrs->SetMemberName(&s.value(), key);
    }
    {
        WideStringStorage s(L"RemainingTime");
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(s.value().c_str()), s.value().size());
        attrs->AddMember(key, &a78);
        attrs->SetMemberName(&s.value(), key);
    }
    {
        WideStringStorage s(L"IsConsideredHostile");
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(s.value().c_str()), s.value().size());
        attrs->AddMember(key, &a88);
        attrs->SetMemberName(&s.value(), key);
    }
}
