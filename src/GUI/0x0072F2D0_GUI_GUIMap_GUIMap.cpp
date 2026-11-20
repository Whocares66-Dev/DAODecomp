namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message);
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
};
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class A, class B, class C, class D> class Attribute {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
}
namespace Messages {
class Observable {
public:
    virtual ~Observable();
    virtual void AddObserver(void* observer);
    virtual void RemoveObserver(void* observer);
    virtual void NotifyObservers();
    int pad[7];
};
}
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>, public Messages::Observable {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace Stub {
class Holder {
public:
    ~Holder();
    int unk0;
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
    char pad0[0x58 - 0x40];
};

class GUIMap : public GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIMap();
    virtual void OnShow();
    virtual void Close();
    void ReleaseMaskResources();
    char pad1[0xc0 - 0x58];
    bool maskActive;
    char pad2[7];
    Stub::Holder holder;
};
}

// FUNCTION: 0x0072F2D0
GUI::GUIMap::~GUIMap()
{
    ReleaseMaskResources();
}
