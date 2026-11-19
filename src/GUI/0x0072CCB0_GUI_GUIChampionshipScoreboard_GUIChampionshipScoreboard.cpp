namespace ECBase {
template <class T>
class ECDynArray {
public:
    ECDynArray();
    ~ECDynArray();
    void DestroyAll(bool freeStorage);
};
}

namespace GUI {
class ChampionshipScoreboardEntry;
}

namespace SmartData {
class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;

template <class A, class B, class C, class D>
class Attribute {
public:
    Attribute(const Attribute& other);
    ~Attribute();
    A* GetAddress_0xC();
};
}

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
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class AttrA {
public:
    virtual ~AttrA();
};

class AttrB {
public:
    virtual ~AttrB();
    int unk4;
};

class AttrBase : public AttrA, public AttrB {
public:
    virtual ~AttrBase();
};

class SmartObject : public Messages::MessageObserver, public AttrBase {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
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
    virtual void OnNotify(void* attribute);
    int pad0[(0xC0 - 0x28) / 4];
    GUIScene(const GUIScene& other);
};

class GUIChampionshipScoreboard : public GUIScene {
public:
    GUIChampionshipScoreboard(const GUIChampionshipScoreboard& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIChampionshipScoreboard();
    SmartData::Attribute<ECBase::ECDynArray<ChampionshipScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUIChampionshipScoreboard_data;
    int pad1[(0xDC - 0xC4) / 4];
};
}

// FUNCTION: 0x0072CCB0
GUI::GUIChampionshipScoreboard::~GUIChampionshipScoreboard()
{
    GUIChampionshipScoreboard_data.GetAddress_0xC()->DestroyAll(false);
}
