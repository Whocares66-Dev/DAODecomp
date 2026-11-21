// Candidate for 0x0064D520 GameModePregame::GameModePregame(void*, void*).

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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};

class Observable {
public:
    virtual void G0();
    virtual void AddObserver(void* o);
    virtual void RemoveObserver(void* o);
    virtual void NotifyObservers(void* m);
    virtual ~Observable();
};
}

namespace SmartData {
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
};
}

namespace ECBase {
template <class K, class V, class P>
class ECHashMap {
public:
    int pad[1];
};

template <class K>
class ECHashParams {
public:
    int pad[1];
};

class ECString {
public:
    int pad[2];
};

template <class T>
class ECDynArray {
public:
    ECDynArray(unsigned int count);
    ~ECDynArray();
    int pad[4];
};
}

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct IndexedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const T& other);
    ~Attribute();
    int pad[sizeof(T) == 1 ? 4 : 7];
};

template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};

class TokenSub {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void Slot5(void* name, unsigned int key);
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int key, void* obj);
    int pad0;
    TokenSub sub4;
};

class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>,
                    public Messages::Observable {
public:
    SmartObject(const SmartObject& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class GameMode : public SmartData::SmartObject {
public:
    GameMode(void* a, void* b);
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf24();
    virtual void vf28();
    virtual unsigned char IsFinished();
    virtual unsigned char IsInterruptible();
    virtual void GetLoadKind();
    virtual bool SetLoadKind(unsigned short kind);
    virtual void OnPausedChanged(bool paused);
    virtual bool ShouldShowSelectionRings();
    virtual bool ShouldUpdateLod();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void UpdateCamera(float dt);
    virtual void GetCameraPose(void* outPosition, void* outOrientation);
    virtual void RetargetCamera();
    virtual void* IsInTargetingMode();
    virtual void SetLodBandEdges();
    virtual void vf6C();
    virtual void UpdateCursorShape(float dt);
    virtual void UpdateInputContext();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    int pad0[(0x58 - 0x24) / 4];
    void* cameraRig;
    int modeNumber;
    unsigned char field_0x60;
    char pad1[3];
    int positionBlendFlag;
    char disablesSaving;
    unsigned char enablesSaving;
    float field_0x6C;
    unsigned int enterTime;
    float idleTime;
    int lastAxisX;
    int lastAxisY;
    char field_0x80;
};

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad0;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    };
    unsigned int len;
    unsigned int cap;
};

template <class T>
class vector {
public:
    vector(unsigned int count);
    ~vector();
    int pad[3];
};
}

unsigned int Crc32Wide(void* data, int length);

class GameModePregame : public GameMode {
public:
    GameModePregame(void* a, void* b);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual ~GameModePregame();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int nextMode);
    virtual void Update(float dt);
    virtual void vf24();
    virtual unsigned char IsInterruptible();
    int field84;
    int field88;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> member8C;
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> member9C;
    std::vector<std::wstring> memberB8;
};

// FUNCTION: 0x0064D520
GameModePregame::GameModePregame(void* a, void* b)
    : GameMode(a, b), member8C(false),
      member9C(ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >(0)),
      memberB8(0)
{
    field88 = 0;
    modeNumber = 8;
    disablesSaving = 1;
    enablesSaving = 0;
    {
        std::wstring name(L"GameModePregame");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        wchar_t* data = name.ptr;
        if (name.cap < 8) data = name.buf;
        unsigned int id = Crc32Wide(data, name.len);
        tm->SetObject(id, this);
        tm->sub4.Slot5(&name, id);
    }
    {
        std::wstring name2(L"ShowStartMenuContents");
        wchar_t* data = name2.ptr;
        if (name2.cap < 8) data = name2.buf;
        unsigned int id = Crc32Wide(data, name2.len);
        ((SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)this)->AddMember(id, &member8C);
        ((SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)this)->SetMemberName(&name2, id);
    }
    {
        std::wstring name3(L"CreditEntryNames");
        wchar_t* data = name3.ptr;
        if (name3.cap < 8) data = name3.buf;
        unsigned int id = Crc32Wide(data, name3.len);
        ((SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)this)->AddMember(id, &member9C);
        ((SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)this)->SetMemberName(&name3, id);
    }
}

