// Candidate for 0x006C57C0 GameModeLoading::GameModeLoading.

class MsgRecv {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MsgRecv();
    int unk4;
};

namespace Messages {
class MessageObserver {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~MessageObserver();
    int observed[4];
};
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData { class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification; template<class M, class N, class S, class O> class Attribute { public: virtual void FindMember(); }; }

class VB20 {
public:
    virtual void vf00();
};

class Stub {
public:
    Stub();
    ~Stub();
    void* ClearDword_0x0();
};

class Guard138 {
public:
    int value;
    int z[3];
};

class ArrivalPoint {
public:
    ArrivalPoint();
    ~ArrivalPoint();
    int pad0[0xa0 / 4];
};

struct GameModeLoadingState {
    GameModeLoadingState();
    int pad0;
    bool begun;
    char pad1[0x78 - 5];
};

class GameMode : public MsgRecv, public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public VB20 {
public:
    GameMode(int a, void* b);
    char gm0[0x5c - 0x24];
    int modeNumber;
    char gm1[0x68 - 0x60];
    unsigned char disablesSaving;
    unsigned char enablesSaving;
    char gm2[0x84 - 0x6a];
};

class GameModeLoading : public GameMode {
public:
    GameModeLoading(int a, void* b);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeLoading();
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update();
    virtual void vf24();
    virtual void vf28();
    virtual bool IsFinished();
    virtual bool IsInterruptible();
    virtual unsigned short GetLoadKind();
    virtual bool SetLoadKind(unsigned short kind);

    unsigned short loadKind;
    char pad0[0x90 - 0x86];
    ArrivalPoint arrivalPoint;
    GameModeLoadingState* state;
    Stub field134;
    Guard138 field138;
    bool interruptible;
    char pad2[0x14c - 0x149];
    int screen;
};

// FUNCTION: 0x006C57C0
GameModeLoading::GameModeLoading(int a, void* b) : GameMode(a, b), loadKind(1), field134()
{
    field138.value = a;
    interruptible = false;
    screen = -1;
    modeNumber = 9;
    field138.z[0] = 0;
    field138.z[1] = 0;
    field138.z[2] = 0;
    disablesSaving = 1;
    enablesSaving = 0;
    GameModeLoadingState* p = new GameModeLoadingState();
    state = p;
}

