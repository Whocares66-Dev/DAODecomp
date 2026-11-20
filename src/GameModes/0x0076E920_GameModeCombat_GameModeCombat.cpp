namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad0;
    union {
        int raw[4];
        wchar_t* ptr;
    } storage;
    unsigned size;
    unsigned capacity;
};
}

class SubTok {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Register(std::wstring* name, unsigned id);
};

namespace SmartData {
class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned id, void* obj);
    int pad0;
    SubTok sub;
};
}

unsigned int Crc32Wide(void* data, int length);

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
class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
};

template<class T, class L, class S, class N> class Attribute : public IAttribute {
public:
    virtual void FindMember();
    virtual void AddMember();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class GameMode : public SmartData::SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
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
    int pad0[(0x5c - 0x24) / 4];
    int modeNumber;
    int pad1[2];
    unsigned char disablesSaving;
    unsigned char enablesSaving;
};

class GameModeExplore : public GameMode {
public:
    GameModeExplore(int a, int b);
    virtual void UpdateLookAtOffset();
    virtual void vf7C();
    virtual void OnPausedChanged(bool paused);
    virtual void UpdateCamera(float dt);
    virtual void RetargetCamera();
    virtual void UpdateCursorShape(float dt);
    virtual void UpdateInputContext();
};

class GameModeCombat : public GameModeExplore {
public:
    GameModeCombat(int a, int b);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeCombat();
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual bool ShouldShowSelectionRings();
    virtual void UpdateLookAtOffset();
};

// FUNCTION: 0x0076E920
GameModeCombat::GameModeCombat(int a, int b) : GameModeExplore(a, b)
{
    {
        std::wstring name(L"GameModeCombat");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        wchar_t* p = name.storage.ptr;
        if (name.capacity < 8) p = (wchar_t*)&name.storage;
        unsigned id = Crc32Wide(p, name.size);
        tm->SetObject(id, this);
        tm->sub.Register(&name, id);
    }
    modeNumber = 1;
    disablesSaving = 1;
    enablesSaving = 0;
}
