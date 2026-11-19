namespace ECBase {
class ECString {
public:
    int pad0[1];
};
template<class T> class ECDynArray {
public:
    ECDynArray(const ECDynArray& other);
    ~ECDynArray();
    int pad0[4];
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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

class AttrBase {
public:
    virtual ~AttrBase();
};

class AttrBase2 {
public:
    virtual ~AttrBase2();
};

class GameMode : public Messages::MessageObserver, public AttrBase, public AttrBase2 {
public:
    GameMode(const GameMode& other);
    virtual ~GameMode();
    int pad[(0x84 - 0x24) / 4];
};

class GameModeMovie : public GameMode {
public:
    GameModeMovie(const GameModeMovie& other);
    virtual ~GameModeMovie();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    bool playing;
    char pad1[3];
    ECBase::ECDynArray<ECBase::ECString> field_0x88;
    bool returnToStartMenu;
    bool disabled;
};

// FUNCTION: 0x006DC480
GameModeMovie::GameModeMovie(const GameModeMovie& other)
    : GameMode(other), playing(other.playing), field_0x88(other.field_0x88)
{
    returnToStartMenu = other.returnToStartMenu;
    disabled = other.disabled;
}
