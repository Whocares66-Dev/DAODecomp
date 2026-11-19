namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageReceiver();
    int unk4;
};
}

namespace Messages {
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int pad[4];
};
}

namespace Messages {
class MessageObserver : public Messages::MessageReceiver, public Messages::Observer {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class Attribute {
public:
    virtual void* GetOwner();
};
}

namespace SmartData {
class Attribute2 {
public:
    virtual void* GetOwner2();
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public SmartData::Attribute, public SmartData::Attribute2 {
public:
    SmartObject();
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIManager : public SmartData::SmartObject {
public:
    GUIManager(void* other);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIManager();
    virtual void* GetOwner();
    virtual void* GetOwner2();
    int pad[13];
};
}

// FUNCTION: 0x00522AE0
void* GUI::GUIManager::Clone()
{
    return new GUI::GUIManager(this);
}
