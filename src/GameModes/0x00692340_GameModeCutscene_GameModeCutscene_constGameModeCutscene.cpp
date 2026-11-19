// Candidate for 0x00692340 GameModeCutscene::GameModeCutscene(const GameModeCutscene&).

namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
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
    virtual void GetClassInfo();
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
    virtual void F0();
    virtual ~IAttribute();
    virtual void HasMember();
};

class SmartObject : public Messages::MessageObserver, public IAttribute, public Messages::Observable {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class GameMode : public SmartData::SmartObject {
public:
    GameMode(const GameMode& other);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    virtual bool AcceptData(void* data);
};

namespace ECBase {
class ECString;
}
namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template <class V, class L, class S, class N>
class Attribute {
public:
    Attribute(const Attribute& other);
    ~Attribute();
    int pad[10];
};
}

class CutscenePlayer;
struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(const Vec3& o) { x = o.x; y = o.y; z = o.z; }
};
struct Quaternion {
    float x, y, z, w;
    Quaternion() {}
    Quaternion(const Quaternion& o) { x = o.x; y = o.y; z = o.z; w = o.w; }
};

class GameModeCutscene : public GameMode {
public:
    GameModeCutscene(const GameModeCutscene& other);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeCutscene();
    virtual bool AcceptData(void* data);
    int pad0[24];
    Vec3 savedCameraPosition;
    Quaternion savedCameraOrientation;
    float savedCameraFov;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> subtitleText;
    bool finished;
    bool skipTelemetrySent;
    char pad2[2];
    CutscenePlayer* player;
    CutscenePlayer* pendingPlayer;
};

// FUNCTION: 0x00692340
GameModeCutscene::GameModeCutscene(const GameModeCutscene& other)
    : GameMode(other),
      savedCameraPosition(other.savedCameraPosition),
      savedCameraOrientation(other.savedCameraOrientation),
      savedCameraFov(other.savedCameraFov),
      subtitleText(other.subtitleText),
      finished(other.finished),
      skipTelemetrySent(other.skipTelemetrySent),
      player(other.player),
      pendingPlayer(other.pendingPlayer)
{
}
