namespace std {
template<class T>
class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};

class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

struct unk_ptr {};

class ArmyInfo {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~ArmyInfo();
};

namespace ECBase {
template<class T>
class ECDynArray {
public:
    void DestroyAll(char freeStorage);
    int pad[4];
};
}

namespace ECBase {
template<class K> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
}

namespace SmartData {
struct NoMemberLookup {};
struct IndexedPointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    int pad[4];
};

template<class T>
class Attribute<ECBase::ECDynArray<T>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    ~Attribute();
    int pad[7];
};

struct IAttribute;
struct NamedMemberLookup {};

template<class K, class V, class P>
class Attribute<ECBase::ECHashMap<K, V, P>, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};

class TokenNameTable {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned int Hash(std::wstring* name);
};

class TokenManager {
public:
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
    int unk0;
    TokenNameTable names;
};
}

namespace ScriptBackend_ns {}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    char pad0[4];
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

class ObservableBase {
public:
    virtual ~ObservableBase();
};
}

namespace SmartData {
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttributesBase;

class SmartObject : public Messages::MessageObserver, public AttributesBase, public Messages::ObservableBase {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    char pad0[0x58 - 0x24];
};
}

class ArmyControl : public SmartData::SmartObject {
public:
    virtual void * GetClassInfo();
    virtual void * Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ArmyControl();
    void ForScript_SetPlotActionSet(int v);
    std::vector<void*> armyInfos;
    SmartData::Attribute<ECBase::ECDynArray<ArmyInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> armies;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> actionSet;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> enabled;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> newActionSet;
    ArmyInfo* defaultArmyInfo;
};

// FUNCTION: 0x006FDFD0
ArmyControl::~ArmyControl()
{
    {
        std::wstring name(L"ArmyControl");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        tm->ClearObject(tm->names.Hash(&name));
    }
    ForScript_SetPlotActionSet(0);
    ((ECBase::ECDynArray<unk_ptr>*)&armyInfos)->DestroyAll(0);
    if (defaultArmyInfo != 0) {
        delete defaultArmyInfo;
        defaultArmyInfo = 0;
    }
}
