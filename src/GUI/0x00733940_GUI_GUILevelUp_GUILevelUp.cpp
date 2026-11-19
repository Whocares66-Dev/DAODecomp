// Candidate for 0x00733940 GUI::GUILevelUp::~GUILevelUp. Check: python tools/daocheck.py <this file>

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad[1];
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
};
}

namespace SmartData {
class AttributeHashBase {
public:
    virtual void* GetOwner();
};

class AttributeHashInner {
public:
    virtual ~AttributeHashInner();
    int pad[(0x38 - 4) / 4];
};

class SmartObject : public Messages::MessageObserver, public AttributeHashBase, public AttributeHashInner {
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
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
};

class GUICharGenBase : public GUI::GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual void OnShow();
    virtual void Close();
};

class GUILevelUp : public GUI::GUICharGenBase {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUILevelUp();
};
}

// FUNCTION: 0x00733940
GUI::GUILevelUp::~GUILevelUp()
{
}
