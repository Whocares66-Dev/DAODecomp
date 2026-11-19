// Candidate for 0x005229C0 GUI::GUIManager::GUIManager.

// Stand-in bases of SmartObject, at +0x0, +0x8, +0x1c and +0x20.
class SmartObjectBase0 {
public:
    virtual void* GetClassInfo();
    int pad;
};

namespace Messages {
class MessageObserver {
public:
    virtual void OnNotify(void* message);
    int pad[4];
};
}

class SmartObjectBase1C {
public:
    virtual void Notify1C();
};

class SmartObjectBase20 {
public:
    virtual ~SmartObjectBase20();
};

namespace SmartData {
class SmartObject : public SmartObjectBase0, public Messages::MessageObserver, public SmartObjectBase1C, public SmartObjectBase20 {
public:
    SmartObject();
};
}

namespace GUI {
class GUIManager : public SmartData::SmartObject {
public:
    GUIManager();
    virtual void* GetClassInfo();
    virtual void Notify1C();
    virtual ~GUIManager();
};
}

// FUNCTION: 0x005229C0
GUI::GUIManager::GUIManager()
{
}
