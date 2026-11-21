// Candidate for 0x006939E0 TutorialControl::TutorialControl (default constructor).

class Tutorial;

namespace ECBase {
template <class T>
class ECDynArray;
template<class K> struct ECHashParams {};
template<class K, class V, class P> class ECHashMap;
}

namespace std {
template <class T>
class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int a,b,c,d;
};

class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int unk0;
    union {
        wchar_t* ptr;
        struct { int a,b,c,d; } buf;
    } storage;
    unsigned int size;
    unsigned int capacity;
};
}

unsigned int Crc32Wide(void* data, int length);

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
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
    virtual ~MessageObserver();
};

class Observable {
public:
    virtual void Slot0();
    virtual void AddObserver(void* observer);
    virtual void RemoveObserver(void* observer);
    virtual void NotifyObservers(void* message);
    int pad[13];
};
}

namespace SmartData {
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember();
    virtual void SetMemberName(void*, unsigned int);
};
template<class T, class L, class S, class N> class Attribute;
template<class T, class S, class N>
class Attribute<T, NamedMemberLookup, S, N> : public IAttribute, public Messages::Observable {
public:
    virtual void FindMember();
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember();
    virtual void SetMemberName(void*, unsigned int);
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttrIface;

class SmartObject : public Messages::MessageObserver, public AttrIface {
public:
    SmartObject();
    virtual ~SmartObject();
};

struct NoMemberLookup {};
struct IndexedPointerMemberLookup {};

template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute() {}
    Attribute(const T& value) throw();
    ~Attribute();
    char pad[0x10];
};

template <>
class Attribute<ECBase::ECDynArray<Tutorial*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const std::vector<void*>& value = std::vector<void*>(0));
    ~Attribute();
    char pad[0x1c];
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int key, SmartObject* obj);
    char pad0[4];
    AttrIface tn;
};
}

typedef SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> DynAttr;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> BoolAttr;
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttr;

class TutorialControl : public SmartData::SmartObject {
public:
    TutorialControl();
    DynAttr attr58;
    BoolAttr attr74;
    unsigned char b84;
    int i88;
    IntAttr attr8c;
    int i9c;
    int ia0;
};

// FUNCTION: 0x006939E0
TutorialControl::TutorialControl()
    : attr58(), attr74(false), b84(0), i88(0), attr8c(0), i9c(0), ia0(0)
{
    SmartData::AttrIface* named = (SmartData::AttrIface*)((char*)this + 0x1c);
    {
        std::wstring s(L"TutorialList");
        unsigned int key = Crc32Wide(s.capacity >= 8 ? (void*)s.storage.ptr : (void*)&s.storage, s.size);
        named->AddMember(key, &attr58);
        named->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"Enabled");
        unsigned int key = Crc32Wide(s.capacity >= 8 ? (void*)s.storage.ptr : (void*)&s.storage, s.size);
        named->AddMember(key, &attr74);
        named->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"TrainingStep");
        unsigned int key = Crc32Wide(s.capacity >= 8 ? (void*)s.storage.ptr : (void*)&s.storage, s.size);
        named->AddMember(key, &attr8c);
        named->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"Tutorials");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int key = Crc32Wide(s.capacity >= 8 ? (void*)s.storage.ptr : (void*)&s.storage, s.size);
        tm->SetObject(key, this);
        tm->tn.SetMemberName(&s, key);
    }
}



