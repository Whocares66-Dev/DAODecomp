// Candidate for 0x006DC320 GameModeMovie::~GameModeMovie.

namespace std {
template<class T> struct allocator { };
class wstring { public: ~wstring(); };
template<class T> class vector {
public:
    ~vector();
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
    int pad4;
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
    virtual ~GameMode();
    int pad[(0x84 - 0x24) / 4];
};

class GameModeMovie : public GameMode {
public:
    virtual ~GameModeMovie();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    int pad0[(0x88 - 0x84) / 4];
    std::vector<std::wstring> movieQueue;
};

// FUNCTION: 0x006DC320
GameModeMovie::~GameModeMovie()
{
}
