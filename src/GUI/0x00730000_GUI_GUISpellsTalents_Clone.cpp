namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    virtual void OnNotified(void* message) = 0;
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

namespace Messages {
class Observable {
public:
    virtual void* GetOwner2();
    virtual void AddObserver(void* observer);
};
}

namespace SmartData {
class AttrA {
public:
    virtual void* GetOwner();
    virtual ~AttrA();
};

class AttrPair : public AttrA, public Messages::Observable {
public:
    virtual ~AttrPair();
};

class SmartObject : public Messages::MessageObserver, public AttrPair {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(void* parent);
    virtual void* OnShow();
    virtual void* Close();
    virtual void* Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
};
}

namespace GUI {
class GUISpellsTalents : public GUI::GUIScene {
public:
    GUISpellsTalents(void* parent) : GUI::GUIScene(parent) {}
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUISpellsTalents();
    virtual void* OnShow();
    virtual void* Close();
    int pad0[(0xc0 - 0x24) / 4];
};
}

// FUNCTION: 0x00730000
void* GUI::GUISpellsTalents::Clone()
{
    return new GUISpellsTalents(this);
}
