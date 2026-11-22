#include <LocString.h>
// These verified headers carry overlapping dependency declarations. Keep each
// dependency variant scoped to its owning header.
#define _VECTOR_
#define _HASH_MAP_
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#include "Messages/MessageReceiver.h"
#define MessageReceiver MessageObserverReceiver
#define Observer MessageObserverBaseObserver
#include "Messages/MessageObserver.h"
#undef Observer
#undef MessageReceiver
#define vector ObserverVector
#define Observable ObserverObservable
#include "Messages/Observer.h"
#undef Observable
#undef vector
// The binary inherits concrete implementations for these two slots (also
// declared concrete in 0x007AD310_PartyTacticEntry_PartyTacticEntry.cpp).
// Move the header's pure-specifiers onto harmless static constants so the
// declarations name those existing base implementations, without a local copy
// of IAttribute or any change to its layout or virtual slot order.
#define HasMember(arg) HasMember(arg); static const int HasMemberPureSpecifier
#define GetMemberId(arg) GetMemberId(arg); static const unsigned int GetMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember


struct CCCreature;
struct TlkString;
namespace ECBase { class ECString; template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {
struct PointerMemberLookup;
struct NoMemberLookup;
struct NamedMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template<class T, class L, class S, class N, int Size = 0>
class Attribute {
public:
    Attribute(const T& value);
    Attribute(const std::wstring& value);
    Attribute(const LocString& value);
    ~Attribute();
    int pad[Size / 4];
};

} 

namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification, 0> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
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
    int unk8;
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> HashPrim;


}
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public HashPrim {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    int pad0[(0x58 - 0x2C) / 4];
};
}

class PartyPickerEntry : public SmartData::SmartObject {
public:
    PartyPickerEntry();
    ~PartyPickerEntry();
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10> objectId;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x28> tag;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10> state;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x34> name;
    SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10> creature;
};


unsigned int __cdecl Crc32Wide(const wchar_t* data, int length);


template<> __declspec(noinline) SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10>::Attribute(unsigned int const& v) { pad[2]=0; *(unsigned int*)&pad[3]=v; }
template<> __declspec(noinline) SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10>::Attribute(int const& v) { pad[2]=0; *(int*)&pad[3]=v; }
template<> __declspec(noinline) SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10>::Attribute(CCCreature* const& v) { pad[2]=0; *(CCCreature**)&pad[3]=v; }
// FUNCTION: 0x00630B80
PartyPickerEntry::PartyPickerEntry()
    : objectId(0), tag(std::wstring()), state(0), name(LocString()), creature((CCCreature*)0)
{
    {
        std::wstring s(L"ObjectID");
        const wchar_t* p = s.cap >= 8 ? s.ptr : (const wchar_t*)&s.ptr;
        unsigned int crc = Crc32Wide(p, s.size);
        static_cast<SmartData::HashPrim*>(this)->AddMember(crc, &objectId);
        static_cast<SmartData::HashPrim*>(this)->SetMemberName(&s, crc);
    }
    {
        std::wstring s(L"Tag");
        const wchar_t* p = s.cap >= 8 ? s.ptr : (const wchar_t*)&s.ptr;
        unsigned int crc = Crc32Wide(p, s.size);
        static_cast<SmartData::HashPrim*>(this)->AddMember(crc, &tag);
        static_cast<SmartData::HashPrim*>(this)->SetMemberName(&s, crc);
    }
    {
        std::wstring s(L"State");
        const wchar_t* p = s.cap >= 8 ? s.ptr : (const wchar_t*)&s.ptr;
        unsigned int crc = Crc32Wide(p, s.size);
        static_cast<SmartData::HashPrim*>(this)->AddMember(crc, &state);
        static_cast<SmartData::HashPrim*>(this)->SetMemberName(&s, crc);
    }
    {
        std::wstring s(L"Name");
        const wchar_t* p = s.cap >= 8 ? s.ptr : (const wchar_t*)&s.ptr;
        unsigned int crc = Crc32Wide(p, s.size);
        static_cast<SmartData::HashPrim*>(this)->AddMember(crc, &name);
        static_cast<SmartData::HashPrim*>(this)->SetMemberName(&s, crc);
    }
    {
        std::wstring s(L"Creature");
        const wchar_t* p = s.cap >= 8 ? s.ptr : (const wchar_t*)&s.ptr;
        unsigned int crc = Crc32Wide(p, s.size);
        static_cast<SmartData::HashPrim*>(this)->AddMember(crc, &creature);
        static_cast<SmartData::HashPrim*>(this)->SetMemberName(&s, crc);
    }
}
