// Candidate for 0x0072B600 GUI::GUIPartyPicker::Clone.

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
    GUIScene(const GUIScene& other);
    int pad0[(0xC0 - 0x28) / 4];
};

class GUIPartyPicker : public GUI::GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIPartyPicker();
    virtual void OnShow();
    virtual void Close();
    __forceinline GUIPartyPicker(const GUIPartyPicker& other) : GUIScene(other) { unkC0 = other.unkC0; }
    unsigned char unkC0;
};
}

// FUNCTION: 0x0072B600
void* GUI::GUIPartyPicker::Clone()
{
    return new GUIPartyPicker(*this);
}
