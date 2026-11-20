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

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace Messages { class Observable { public: virtual ~Observable(); }; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class U, class V, class W> class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
}

class GameMode : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> {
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
