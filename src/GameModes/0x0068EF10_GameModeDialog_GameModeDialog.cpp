// Candidate for 0x0068EF10 GameModeDialog::~GameModeDialog.

void operator delete(void* p) throw();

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

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
};

class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class M, class L, class S, class N> class Attribute : public IAttribute {
public:
    virtual void FindMember();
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
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    virtual bool AcceptData(void* data);
};

class ConversationData {
public:
    ~ConversationData();
    int pad[0xe8 / 4];
};

namespace std {
template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    int pad[4];
};
}

class WStr {
public:
    ~WStr();
    int pad[7];
};

namespace std { template<class T> class list {
public:
    void _Tidy() throw();

    int pad[4];
};

} // namespace std

namespace Multithreading { template<class T> class SynchSafePointer {
public:
    void Release();
    ~SynchSafePointer() { Release(); }
    int pad[4];
};

} // namespace Multithreading

class CutscenePlayer {
public:
    ~CutscenePlayer();
};

namespace Renderer {
class FrameBufferEffect {
public:
    virtual ~FrameBufferEffect();
};
}

class Buf {
public:
    void* p;
    int a;
    int b;
    ~Buf() throw() {
        if (p != 0) {
            operator delete(p);
        }
        p = 0;
        a = 0;
        b = 0;
        reinterpret_cast<std::list<int>*>(reinterpret_cast<char*>(this) - 0x10)->_Tidy();
    }
};



class GameModeDialog : public GameMode {
public:
    char padBase[0x84 - sizeof(GameMode)];
    ConversationData conversationData;
    int pad1[(0x1a4 - 0x16c) / 4];
    std::vector<void*> offeredReplies;
    int pad1b[1];
    std::vector<void*> deactivatedHostiles;
    int pad2[(0x1d0 - 0x1c8) / 4];
    WStr conversationName;
    WStr soundProjectName;
    CutscenePlayer* lineCutscene;
    int pad3[(0x238 - 0x20c) / 4];
    WStr unk238;
    int pad6[(0x260 - 0x254) / 4];
    std::list<int> unk260;
    Buf unk270;
    int pad7[(0x290 - 0x27c) / 4];
    std::list<int> unk290;
    Buf unk2A0;
    int pad4[(0x2cc - 0x2ac) / 4];
    Renderer::FrameBufferEffect* depthOfFieldEffect;
    int pad5[(0x2f0 - 0x2d0) / 4];
    std::vector<void*> keptCreatures;
    Multithreading::SynchSafePointer<int> syncPtr;

    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual bool AcceptData(void* data);
    virtual ~GameModeDialog();
};

// FUNCTION: 0x0068EF10
GameModeDialog::~GameModeDialog()
{
    CutscenePlayer* p = lineCutscene;
    if (p != 0) {
        delete p;
        lineCutscene = 0;
    }
    if (depthOfFieldEffect != 0) {
        delete depthOfFieldEffect;
        depthOfFieldEffect = 0;
    }
}
