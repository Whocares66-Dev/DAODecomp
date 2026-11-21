// Candidate for 0x0061BD50 GUIISOEntry::GUIISOEntry.

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    const wchar_t* Data() const {
        const wchar_t* p = ptr;
        if (capacity < 8) p = (const wchar_t*)&ptr;
        return p;
    }
    int unk0;
    const wchar_t* ptr;
    int pad[3];
    unsigned int size;
    unsigned int capacity;
};
}

namespace ECBase {
class ECString;
template<class K, class V, class P> class ECHashMap;
template<class K> class ECHashParams;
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

class Observable { public: virtual ~Observable(); int pad[13]; };

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
    virtual ~MessageObserver();
};
}

namespace SmartData {
class NoMemberLookup;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;

class IAttribute {
public:
    virtual void FindMember();
    virtual void vf04();
    virtual void HasMember(unsigned int key);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void GetMemberId(unsigned int key);
    virtual void GetMemberName();
    virtual void vf20();
    virtual void vf24();
    virtual void SetFromText(void* text);
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void CreateMemberIterator();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(void* value);
};



template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    Attribute() {}
    virtual void FindMember();
    virtual void GetMemberName();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void SetFromText(void* text);
    virtual void CreateMemberIterator();
    virtual void Set(void* value);
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const std::wstring& value);
    virtual ~Attribute();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void GetMemberName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(void* value);
    int pad[9];
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

unsigned int __cdecl Crc32Wide(const wchar_t* data, int length);

class GUIISOEntry : public SmartData::SmartObject {
public:
    GUIISOEntry(void* isoCode, void* name);
    virtual ~GUIISOEntry();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m58;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m80;
};

// FUNCTION: 0x0061BD50
GUIISOEntry::GUIISOEntry(void* isoCode, void* name)
    : m58(std::wstring()), m80(std::wstring())
{
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* base =
        (SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this + 0x1c);
    {
        std::wstring tag(L"ISOCode");
        unsigned int h = Crc32Wide(tag.Data(), tag.size);
        base->AddMember(h, &m58);
        base->SetMemberName(&tag, h);
    }
    {
        std::wstring tag(L"Name");
        unsigned int h = Crc32Wide(tag.Data(), tag.size);
        base->AddMember(h, &m80);
        base->SetMemberName(&tag, h);
    }
    m58.Set(isoCode);
    m80.Set(name);
}


