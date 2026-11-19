// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4, 0 bytes differ in 0x0072EDA0 itself (all 5 instructions and jmp match). Remaining: compiler-generated vector deleting destructor ??_EGUIWorldMap at 0x00408240 differs by 8 bytes (not this function); likely a stand-in layout/virtual-table detail I did not pin down. Hierarchy used: MessageReceiver(size 8, pad4) + Observer(OnNotified slot0, OnNotify slot1, size 0x14 with observed[4]) = MessageObserver 0x1C; SmartObject adds AttrStandIn1C (vptr only, +0x1C) and AttrStandIn20 (+0x20, int). Real Observer layout (OnNotified before OnNotify) was inferred from vtable name checks. Names of vtable entries check out.
// Candidate for 0x0072EDA0 GUI::GUIWorldMap::~GUIWorldMap.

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
    virtual void OnNotified(void* attribute);
    virtual void OnNotify(void* message) = 0;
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
class AttrStandIn1C {
public:
    virtual ~AttrStandIn1C();
};

class AttrStandIn20 {
public:
    virtual ~AttrStandIn20();
    int value;
};

class SmartObject : public Messages::MessageObserver, public AttrStandIn1C, public AttrStandIn20 {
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
    virtual void* OnShow();
    virtual void* Close();
    virtual void* Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
};

class GUIWorldMap : public GUI::GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIWorldMap();
    virtual void* Close();
};
}

// FUNCTION: 0x0072EDA0
GUI::GUIWorldMap::~GUIWorldMap()
{
}
