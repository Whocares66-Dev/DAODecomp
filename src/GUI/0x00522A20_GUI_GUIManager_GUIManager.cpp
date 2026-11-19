// Candidate for 0x00522A20 GUI::GUIManager::~GUIManager.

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
}

namespace Messages {
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    void* observed[4];
};
}

namespace Messages {
class MessageObserver : public Messages::MessageReceiver, public Messages::Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

// Stand-in bases of SmartObject, at +0x1c and +0x20.
class SmartObjectBase1C {
public:
    virtual void Notify1C();
};

class SmartObjectBase20 {
public:
    virtual ~SmartObjectBase20();
};

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public SmartObjectBase1C, public SmartObjectBase20 {
public:
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIManager : public SmartData::SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIManager();
};
}

// FUNCTION: 0x00522A20
GUI::GUIManager::~GUIManager()
{
}
