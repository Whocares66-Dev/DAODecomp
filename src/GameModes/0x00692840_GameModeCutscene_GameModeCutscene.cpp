// Candidate for 0x00692840 GameModeCutscene::GameModeCutscene(int, void*).

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int unk0;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    };
    unsigned int size;
    unsigned int capacity;
};
}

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

namespace ECBase { class ECString; template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData { class IAttribute; class NoMemberLookup; class NamedMemberLookup; class InternalStorage; class ObserverNotification; template<class V, class L, class S, class N> class Attribute; }
namespace SmartData {
class IAttribute {
public:
    virtual void FindMember() = 0;
    virtual ~IAttribute();
    virtual void HasMember();
};

template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class GameMode : public SmartData::SmartObject {
public:
    GameMode(int arg1, void* camera);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    virtual bool AcceptData(void* data);
};

namespace ECBase {
class ECString;
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}
namespace SmartData {
class NoMemberLookup;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
template <class V, class L, class S, class N>
class Attribute {
public:
    Attribute(std::wstring& value);
    ~Attribute();
    int pad[10];
};
}

class CutscenePlayer;
struct Vec3 {
    float x, y, z;
};
struct Quaternion {
    float x, y, z, w;
    Quaternion() { x = 0.0f; y = 0.0f; z = 0.0f; w = 1.0f; }
};

unsigned int Crc32Wide(void* data, int length);

class GameModeCutscene : public GameMode {
public:
    GameModeCutscene(int arg1, void* camera);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeCutscene();
    virtual bool AcceptData(void* data);
    char padA[0x5c - 0x24];
    int modeNumber;
    char padB[0x68 - 0x60];
    bool disablesSaving;
    bool enablesSaving;
    char padC[0x84 - 0x6a];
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

// FUNCTION: 0x00692840
GameModeCutscene::GameModeCutscene(int arg1, void* camera)
    : GameMode(arg1, camera), subtitleText(std::wstring())
{
    finished = false;
    skipTelemetrySent = false;
    player = 0;
    pendingPlayer = 0;
    modeNumber = 5;
    disablesSaving = true;
    enablesSaving = false;
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* na = (SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this + 0x1c);
    std::wstring name(L"SubtitleText");
    void* data = name.ptr;
    if (name.capacity < 8) data = name.buf;
    unsigned int key = Crc32Wide(data, name.size);
    na->AddMember(key, &subtitleText);
    na->SetMemberName(&name, key);
}

