// Candidate for 0x00693DE0 TutorialControl::~TutorialControl.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class Tutorial;

namespace ECBase {
class unk_ptr;
template <class T> class ECHashParams;
template <class K, class V, class P> class ECHashMap;
template <class T>
class ECDynArray {
public:
    void DestroyAll(char freeStorage);
};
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
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
struct IndexedPointerMemberLookup {};
class IAttribute;
template <class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    char pad[0x10];
};
class AttrIface {
public:
    virtual void FindMember();
    virtual ~AttrIface();
};
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public AttrIface, public Messages::Observable {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject(void* unused);
    virtual ~SmartObject();
};

template <>
class Attribute<ECBase::ECDynArray<Tutorial*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    ~Attribute();
    char pad[0x18];
};

class TokenSub {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual unsigned int GetHash(std::wstring* name);
};

class TokenManager {
public:
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
    char pad0[4];
    TokenSub sub;
};
}

class InputModes {
public:
    static void* Get();
    void Pop(void* name);
};

class TutorialControl : public SmartData::SmartObject {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~TutorialControl();
    SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr74;
    unsigned char b84;
    int i88;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr8c;
    int i9c;
    int ia0;
};

// FUNCTION: 0x00693DE0
TutorialControl::~TutorialControl()
{
    ((ECBase::ECDynArray<ECBase::unk_ptr>*)((Stub*)&attr58)->GetAddress_0xC())->DestroyAll(0);
    attr58.vf9();
    {
        std::wstring name(L"Tutorials");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        tm->ClearObject(tm->sub.GetHash(&name));
    }
    {
        std::wstring name(L"TrainingTutorialMode");
        ((InputModes*)InputModes::Get())->Pop(&name);
    }
}
