namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver() {}
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer() {}
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver() {}
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class AttrBase {
public:
    virtual void* GetOwner();
    virtual ~AttrBase() {}
};
class AttrOther {
public:
    virtual ~AttrOther() {}
    int unk4[3];
};
class SmartObject : public Messages::MessageObserver, public SmartData::AttrBase, public SmartData::AttrOther {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject() {}
    virtual void* GetOwner();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const GUIScene& other);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    char pad1[0x90];
};

class GUIFadeToBlackLoading : public GUI::GUIScene {
public:
    GUIFadeToBlackLoading(const GUIFadeToBlackLoading& other) : GUIScene(other) { unkC0 = other.unkC0; }
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIFadeToBlackLoading();
    virtual void OnShow();
    bool unkC0;
};
}

// FUNCTION: 0x00728960
void* GUI::GUIFadeToBlackLoading::Clone()
{
    return new GUIFadeToBlackLoading(*this);
}
