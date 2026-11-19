// best attempt, score 4 (0 = match), Claude Haiku 5.5: score 4: 0 bytes differ in the function itself; body is empty ~GUIPartyPicker() on a stand-in hierarchy (MessageReceiver@0, Observer@8, AttrA@0x1c, AttrB@0x20, GUIScene pad to 0xC0) with skeleton slot order and OnNotified named as library. Remaining: 1 reference problem, compiler-generated vector deleting dtor thunk ??_EGUIPartyPicker WBM@ at 0x00408240 differs (8 bytes) - likely the Observer base's deleting-dtor thunk layout (Observer needs a different dtor/ops form, or the non-virtual base layout differs). Not pursued further.
// Candidate for 0x0072B4B0 GUI::GUIPartyPicker::~GUIPartyPicker.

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

class Attribute : public AttrA, public AttrB {
public:
    virtual ~Attribute();
};

class SmartObject : public Messages::MessageObserver, public Attribute {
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
    int pad0[(0xC0 - 0x30) / 4];
};

class GUIPartyPicker : public GUI::GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIPartyPicker();
    virtual void OnShow();
    virtual void Close();
};
}

// FUNCTION: 0x0072B4B0
GUI::GUIPartyPicker::~GUIPartyPicker()
{
}
