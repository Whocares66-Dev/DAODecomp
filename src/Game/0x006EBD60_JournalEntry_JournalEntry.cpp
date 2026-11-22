// Candidate for 0x006EBD60 JournalEntry::JournalEntry.

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int unk0;
    int ptr;            // +0x04: SSO buffer or heap pointer
    int u8[3];
    unsigned int size;  // +0x14
    unsigned int cap;   // +0x18
};
}

class LocString {
public:
    LocString();
    int unk0;
    int unk4;
    std::wstring text;  // +0x8
    int tail[1];        // size 0x28
};

namespace ECBase {
template <class K, class V, class P> class ECHashMap { public: int pad; };
template <class K> class ECHashParams { public: int pad; };
class ECString { public: int pad[10]; };
class TlkString { public: int pad[13]; };
}

unsigned int Crc32Wide(void* data, int length);



class Stub {
public:
    void* GetAddress_0xC();
    class TailCallVirtual {
    public:
        void TailCallVirtual_0xC(void* owner);
    };
};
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



namespace Messages {
struct ClassInfo;
class MessageReceiver {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad4;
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
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}


#include "Messages/IObservable.h"
namespace Messages {
class Observable : public IObservable {
public:
    virtual ~Observable();
    virtual void AddObserver(void*);
    virtual void RemoveObserver(void*);
    virtual void NotifyObservers(void*);
    void* observers;
};
}
class TlkString;
namespace SmartData {
class NoMemberLookup {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification : public Messages::Observable {};
template<class T> struct AttributeSize { enum { value = 0x28 }; };
template<> struct AttributeSize<TlkString> { enum { value = 0x34 }; };
template<> struct AttributeSize<bool> { enum { value = 0x10 }; };
template<class K, class V, class P> struct AttributeSize<ECBase::ECHashMap<K,V,P> > { enum { value = 0x3c }; };
template<class T> struct AttributeValue { typedef std::wstring type; };
template<> struct AttributeValue<TlkString> { typedef LocString type; };
template<> struct AttributeValue<bool> { typedef bool type; };
template<class T, class L = NoMemberLookup, class S = InternalStorage, class N = ObserverNotification>
class Attribute : public IAttribute, public N {
public:
    Attribute(const typename AttributeValue<T>::type& value);
    virtual void* FindMember(unsigned);
    virtual ~Attribute();
    virtual void AddMember(unsigned, void*);
    virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(void*, unsigned);
    virtual void* GetMemberName(unsigned);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    int pad0[AttributeSize<T>::value / 4 - 3];
};
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup> {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class JournalEntry : public SmartData::SmartObject {
public:
    JournalEntry();
    virtual ~JournalEntry();
    SmartData::Attribute<ECBase::ECString> resRef;
    SmartData::Attribute<TlkString> name;
    SmartData::Attribute<TlkString> description;
    SmartData::Attribute<ECBase::ECString> parentPlot;
    SmartData::Attribute<ECBase::ECString> areaTag;
    SmartData::Attribute<bool> completed;
    SmartData::Attribute<ECBase::ECString> plotGroup;
    SmartData::Attribute<bool> updated;
    SmartData::Attribute<ECBase::ECString> offerId;
};

// FUNCTION: 0x006EBD60
JournalEntry::JournalEntry()
    : resRef(std::wstring()),
      name(LocString()),
      description(LocString()),
      parentPlot(std::wstring()),
      areaTag(std::wstring()),
      completed(false),
      plotGroup(L""),
      updated(false),
      offerId(std::wstring())
{
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup>* self = this;
    unsigned int key;
    {
        std::wstring name(L"ResRef");
        key = Crc32Wide(name.cap >= 8 ? (void*)name.ptr : (void*)&name.ptr, name.size);
        self->AddMember(key, &resRef);
        self->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Name");
        key = Crc32Wide(name.cap >= 8 ? (void*)name.ptr : (void*)&name.ptr, name.size);
        self->AddMember(key, &this->name);
        self->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Description");
        key = Crc32Wide(name.cap >= 8 ? (void*)name.ptr : (void*)&name.ptr, name.size);
        self->AddMember(key, &description);
        self->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"ParentPlot");
        key = Crc32Wide(name.cap >= 8 ? (void*)name.ptr : (void*)&name.ptr, name.size);
        self->AddMember(key, &parentPlot);
        self->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"AreaTag");
        key = Crc32Wide(name.cap >= 8 ? (void*)name.ptr : (void*)&name.ptr, name.size);
        self->AddMember(key, &areaTag);
        self->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Completed");
        key = Crc32Wide(name.cap >= 8 ? (void*)name.ptr : (void*)&name.ptr, name.size);
        self->AddMember(key, &completed);
        self->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"PlotGroup");
        key = Crc32Wide(name.cap >= 8 ? (void*)name.ptr : (void*)&name.ptr, name.size);
        self->AddMember(key, &plotGroup);
        self->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Updated");
        key = Crc32Wide(name.cap >= 8 ? (void*)name.ptr : (void*)&name.ptr, name.size);
        self->AddMember(key, &updated);
        self->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"OfferId");
        key = Crc32Wide(name.cap >= 8 ? (void*)name.ptr : (void*)&name.ptr, name.size);
        self->AddMember(key, &offerId);
        self->SetMemberName(&name, key);
    }
}
