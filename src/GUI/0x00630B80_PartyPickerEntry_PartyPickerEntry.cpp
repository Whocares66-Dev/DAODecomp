#include <LocString.h>
#include "Messages/IObservable.h"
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

namespace Messages { class Observable : public IObservable { public: virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*); }; }
namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember(unsigned int);
    virtual ~IAttribute();
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification, 0> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    int unk8;
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> HashPrim;


}
namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public HashPrim {
public:
    SmartObject();
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    int pad0[(0x58 - 0x28) / 4];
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
