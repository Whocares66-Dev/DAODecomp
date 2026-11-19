namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad0;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotified(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
};
}

class SmartAttrA {
public:
    virtual ~SmartAttrA();
    virtual void* GetOwner();
};

class SmartAttrB {
public:
    virtual ~SmartAttrB();
};

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public SmartAttrA, public SmartAttrB {
public:
    int pad0[(0x58 - 0x24) / 4];
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const GUIScene& other);
    virtual void OnNotify(void* message);
    virtual void OnNotified(void* attribute);
    int pad0[(0xc0 - 0x58) / 4];
};

class GUIContentManager : public GUI::GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
};
}

// FUNCTION: 0x00723E20
void* GUI::GUIContentManager::Clone()
{
    return new GUIContentManager(*this);
}
