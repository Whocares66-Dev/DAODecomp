namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t* ptr;
        unsigned int buffer[4];  // Inline storage for eight UTF-16 code units.
    } storage;
    int size;
    unsigned int capacity;

    wstring(const wchar_t* s);
    ~wstring();
};
}

unsigned int Crc32Wide(void* data, int length);

namespace ECBase {
template<class T> struct ECHashParams;
template<class K, class V, class P> class ECHashMap;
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
    virtual void OnNotify(void* message);
};

class IObservable {
public:
    virtual ~IObservable();
};

class Observable : public IObservable {
public:
    int unk4;
};
}

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
class ObserverNotification : public Messages::Observable {};

class IAttribute {
public:
    virtual IAttribute* FindMember(unsigned int key);
    virtual ~IAttribute();
    virtual bool HasMember(unsigned int key);
    virtual void AddMember(unsigned int key, IAttribute* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(const std::wstring& name, unsigned int key);
};

template<class T, class Lookup, class Storage, class Notification>
class Attribute : public IAttribute, public Notification {
public:
    virtual IAttribute* FindMember(unsigned int key);
    virtual void AddMember(unsigned int key, IAttribute* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(const std::wstring& name, unsigned int key);
    int unkC[12];
};

template<>
class Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification>
    : public IAttribute, public ObserverNotification {
public:
    Attribute(const unsigned int& value) throw();
    ~Attribute();
    unsigned int value;
};

typedef ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > MemberMap;
typedef Attribute<MemberMap, NamedMemberLookup, InternalStorage, ObserverNotification> MemberTable;
typedef Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification> UIntAttribute;

class SmartObject : public Messages::MessageObserver, public MemberTable {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class ClassRank : public SmartData::SmartObject {
public:
    ClassRank();
    virtual ~ClassRank();

    SmartData::UIntAttribute classId;
    SmartData::UIntAttribute rank;
};

// FUNCTION: 0x006A9D20
ClassRank::ClassRank() : classId(0u), rank(0u)
{
    {
        std::wstring name(L"ClassID");
        void* data = name.capacity >= 8 ? name.storage.ptr : static_cast<void*>(name.storage.buffer);
        unsigned int key = Crc32Wide(data, name.size);
        static_cast<SmartData::MemberTable*>(this)->AddMember(key, &classId);
        static_cast<SmartData::MemberTable*>(this)->SetMemberName(name, key);
    }
    {
        std::wstring name(L"Rank");
        void* data = name.capacity >= 8 ? name.storage.ptr : static_cast<void*>(name.storage.buffer);
        unsigned int key = Crc32Wide(data, name.size);
        static_cast<SmartData::MemberTable*>(this)->AddMember(key, &rank);
        static_cast<SmartData::MemberTable*>(this)->SetMemberName(name, key);
    }
}
