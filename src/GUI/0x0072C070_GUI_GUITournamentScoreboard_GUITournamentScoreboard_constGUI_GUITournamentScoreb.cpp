// Candidate for 0x0072C070 GUI::GUITournamentScoreboard::GUITournamentScoreboard(const GUI::GUITournamentScoreboard&).

namespace ECBase {
template <class T>
class ECDynArray {
public:
    ECDynArray();
    ~ECDynArray();
};
}

namespace GUI {
class TournamentScoreboardEntry;
}

namespace SmartData {
class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;

template <class A, class B, class C, class D>
class Attribute {
public:
    Attribute(const Attribute& other);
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
    virtual void OnNotified(void* message);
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
    virtual void OnNotified(void* message);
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
    virtual void OnNotified(void* attribute);
    int pad0[(0xC0 - 0x28) / 4];
    GUIScene(const GUIScene& other);
};

class GUITournamentScoreboard : public GUIScene {
public:
    GUITournamentScoreboard(const GUITournamentScoreboard& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUITournamentScoreboard();
    SmartData::Attribute<ECBase::ECDynArray<TournamentScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUITournamentScoreboard_data;
};
}

// FUNCTION: 0x0072C070
GUI::GUITournamentScoreboard::GUITournamentScoreboard(const GUITournamentScoreboard& other)
    : GUIScene(other), GUITournamentScoreboard_data(other.GUITournamentScoreboard_data)
{
}
