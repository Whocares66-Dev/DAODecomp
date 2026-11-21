// Candidate for 0x006EC420 PlotGroup::PlotGroup.

#include "Messages/IObservable.h"
namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember(unsigned int token) = 0;
    virtual ~IAttribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value) = 0;
    virtual void RemoveMember(unsigned int key) = 0;
    virtual unsigned char SetMemberName(void* name, unsigned int key) = 0;
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key) = 0;
    virtual void vf20() = 0;
    virtual void NotifyObservers() = 0;
    virtual void SetFromText(void* text) = 0;
    virtual void* GetTextInto(void* outText) = 0;
    virtual void* GetText(void* out) = 0;
    virtual double GetNumber() = 0;
    virtual int* GetTypeTag() = 0;
    virtual bool SetFromAttribute(void* other) = 0;
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();


};
}




unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class Observable : public IObservable {
public:
    void AddObserver(void*);
    void RemoveObserver(void*);
    void NotifyObservers(void*);
};
}

namespace ECBase {
class ECString {
public:
    int pad[10];
};
template<class K, class V, class P> class ECHashMap {};
template<class K> class ECHashParams {};
}

class TlkString {
public:
    int pad[13];
};

namespace SmartData {

class NoMemberLookup {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T, class L, class S, class O>
class Attribute {
public:
    char pad0[0x28];
    Attribute(const T& v);
    ~Attribute();
};
template<class L, class S, class O>
class Attribute<TlkString, L, S, O> {
public:
    char pad0[0x34];
    Attribute(const TlkString& v);
    ~Attribute();
};
template<class L, class S, class O>
class Attribute<bool, L, S, O> {
public:
    char pad0[0x10];
    Attribute(const bool& v) throw();
    ~Attribute();
};
template<class L, class S, class O>
class Attribute<unsigned short, L, S, O> {
public:
    char pad0[0x10];
    Attribute(const unsigned short& v) throw();
    ~Attribute();
};
template<class L, class S, class O>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, L, S, O> : public IAttribute, public Messages::Observable {
public:
    void* FindMember(unsigned int);
    void AddMember(unsigned int key, void* value);
    void RemoveMember(unsigned int);
    unsigned char SetMemberName(void* name, unsigned int key);
    void* GetMemberName(unsigned int);
    void vf20(); void NotifyObservers(); void SetFromText(void*); void* GetTextInto(void*); void* GetText(void*); double GetNumber(); int* GetTypeTag(); bool SetFromAttribute(void*);
    void* CreateMemberIterator();
    char pad0[0x34];
};
}


namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad;
    union { wchar_t* ptr; int inl[4]; } storage;
    unsigned int size;
    unsigned int capacity;
    void* Data() { void* p = storage.ptr; if (capacity < 8) p = &storage; return p; }
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
    virtual void OnNotify(void*);
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class PlotGroup : public SmartData::SmartObject {
public:
    PlotGroup(void* resRefIn, void* nameIn);
    virtual ~PlotGroup();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> resRef;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> name;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> expandedInCurrentQuests;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> expandedInCompletedQuests;
    SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> priority;
};

// FUNCTION: 0x006EC420
PlotGroup::PlotGroup(void* resRefIn, void* nameIn)
    : resRef(*(const ECBase::ECString*)resRefIn),
      name(*(const TlkString*)nameIn),
      expandedInCurrentQuests((*(bool*)&resRefIn = true, *(bool*)&resRefIn)),
      expandedInCompletedQuests((*(bool*)&resRefIn = true, *(bool*)&resRefIn)),
      priority((resRefIn = (void*)0xffff, *(unsigned short*)&resRefIn))
{
    {
        std::wstring s(L"ResRef");
        unsigned int& key = *(unsigned int*)&resRefIn;
        key = Crc32Wide(s.Data(), s.size);
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->AddMember(key, &resRef);
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"Name");
        unsigned int key = Crc32Wide(s.Data(), s.size);
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->AddMember(key, &name);
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"ExpandedInCurrentQuests");
        unsigned int key = Crc32Wide(s.Data(), s.size);
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->AddMember(key, &expandedInCurrentQuests);
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"ExpandedInCompletedQuests");
        unsigned int key = Crc32Wide(s.Data(), s.size);
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->AddMember(key, &expandedInCompletedQuests);
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"Priority");
        unsigned int key = Crc32Wide(s.Data(), s.size);
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->AddMember(key, &priority);
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->SetMemberName(&s, key);
    }
}
