struct ClassInfo {
    int id;
    ClassInfo* parent;
};

namespace std {
template <class T> struct vector {
    vector(const vector& other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
struct wstring {
    wstring(const wstring& source);
    ~wstring();
    int pad[7];
};
}

namespace ECBase {
template <class K, class V, class P> struct ECHashMap;
template <class T> struct ECHashParams;
struct ECString;
}

namespace Messages {
class Observable { public: virtual ~Observable(); };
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
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    std::vector<void*> observed;
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class IAttribute { public: virtual void* FindMember(unsigned int); };
struct NamedMemberLookup;
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template <class A, class B, class C, class D> struct Attribute {
    Attribute(void* src);
    ~Attribute();
    int pad[10];
};
template <> struct Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
    Attribute(void* src);
    ~Attribute();
    virtual void* FindMember(unsigned int);
    int pad[13];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject(void* unused);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};

}

namespace Eclipse {
class GroupedInputMappings : public SmartData::SmartObject {
public:
    GroupedInputMappings(const GroupedInputMappings& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GroupedInputMappings();
    static ClassInfo s_classInfo;
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrMap;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrString;
    std::wstring name;
    std::vector<unsigned int> ids;
};
}

// FUNCTION: 0x008951B0
Eclipse::GroupedInputMappings::GroupedInputMappings(const GroupedInputMappings& other)
    : SmartData::SmartObject((void*)&other), attrMap((void*)&other.attrMap), attrString((void*)&other.attrString),
      name(other.name), ids(other.ids)
{
}
