namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T>
class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace ECBase {
struct ECString { int pad[1]; };
template<class K, class V, class P> struct ECHashMap { int pad[1]; };
template<class K> struct ECHashParams { int pad[1]; };
}

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

class IAttribute {
public:
    virtual void FindMember();
    virtual void vf04();
    virtual void HasMember(void* name);
    virtual void AddMember(void* a);
    virtual void RemoveMember(unsigned int key);
    virtual void SetMemberName(void* a);
    virtual unsigned int GetMemberId(void* name);
};

class AttrNotify {
public:
    virtual void vf00();
};

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
};

template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public AttrNotify {
public:
    virtual void FindMember();
    virtual void AddMember(void* a);
    virtual void RemoveMember(unsigned int key);
    virtual void SetMemberName(void* a);
    int pad[0xd];
    ~Attribute();
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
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
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace Eclipse {
namespace GroupedInputMappings {
class GroupedInputs : public SmartData::SmartObject {
public:
    virtual ~GroupedInputs();
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field58;
    char p58[0xf];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field68;
    char p68[0xf];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field78;
    char p78[0x27];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fieldA0;
    char pA0[0x27];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fieldC8;
    char pC8[0x27];
    std::vector<void*> firstKeyMappings;
    std::vector<void*> secondKeyMappings;
    char p110[0xc];
    std::wstring name;
    char p138[4];
};
}
}

// FUNCTION: 0x00893E80
Eclipse::GroupedInputMappings::GroupedInputs::~GroupedInputs()
{
    SmartData::IAttribute* attr = this;
    {
        std::wstring desc(L"Description");
        attr->RemoveMember(attr->GetMemberId(&desc));
    }
    {
        std::wstring desc(L"PrimaryMappedKey");
        attr->RemoveMember(attr->GetMemberId(&desc));
    }
    {
        std::wstring desc(L"SecondaryMappedKey");
        attr->RemoveMember(attr->GetMemberId(&desc));
    }
    {
        std::wstring desc(L"RemappingPrimary");
        attr->RemoveMember(attr->GetMemberId(&desc));
    }
    {
        std::wstring desc(L"RemappingSecondary");
        attr->RemoveMember(attr->GetMemberId(&desc));
    }
}





