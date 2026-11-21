// Candidate for 0x00719080 GameModeGUI::GameModeGUI(int, bool).

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int unk0;
    int storage[4];
    int size;
    unsigned int capacity;
};
}

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

unsigned int __cdecl Crc32Wide(void* data, int length);

class FindAbilityChainsMessage;
class AreaTransitionMessage;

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

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }

namespace SmartData {
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};

struct NoMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    SmartObject(const SmartObject& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};

template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(void* src);
    ~Attribute();
    int pad[4];
};
}

class GameMode : public SmartData::SmartObject {
public:
    GameMode(int a, int b);
    GameMode(const GameMode& other);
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
    int pad0[(0x5c - 0x24) / 4];
    int modeNumber;
    int pad1[(0x84 - 0x60) / 4];
};

class GameModeGUI : public GameMode {
public:
    GameModeGUI(int a, int b);
    GameModeGUI(const GameModeGUI& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeGUI();
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual unsigned char IsFinished();
    virtual unsigned char IsInterruptible();
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> closeSceneCompletely;
    bool wasPaused;
    unsigned char unk95;
    int screen;
};

__forceinline void* ClearFlagAddress(int& b)
{
    *(bool*)&b = false;
    return &b;
}

// FUNCTION: 0x00719080
GameModeGUI::GameModeGUI(int a, int b)
    : GameMode(a, b), closeSceneCompletely(ClearFlagAddress(b))
{
    unsigned int key;
    wasPaused = false;
    unk95 = 1;
    screen = -1;
    modeNumber = 3;
    { std::wstring name(L"FindAbilityChainsMessage"); MessageFactoryRegistry::Get()->RegisterText<FindAbilityChainsMessage>(name); }
    { std::wstring name(L"AreaTransitionMessage"); MessageFactoryRegistry::Get()->RegisterText<AreaTransitionMessage>(name); }
    {
        std::wstring name(L"CloseSceneCompletely");
        void* p; if (name.capacity >= 8) p = *(void**)&name.storage[0]; else p = &name.storage[0];
        key = Crc32Wide(p, name.size);
        ((SmartData::IAttribute*)this)->AddMember(key, &closeSceneCompletely);
        ((SmartData::IAttribute*)this)->SetMemberName(&name, key);
    }
}
