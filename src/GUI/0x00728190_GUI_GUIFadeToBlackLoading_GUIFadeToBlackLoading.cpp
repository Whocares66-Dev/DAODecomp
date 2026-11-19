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
}

namespace Messages {
class Observer {
public:
    virtual void OnNotified(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer() {}
    int observed[4];
};
}

namespace Messages {
class MessageObserver : public Messages::MessageReceiver, public Messages::Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver() {}
    virtual void OnNotified(void* message);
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
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
};
}

namespace GUI {
class GUIFadeToBlackLoading : public GUI::GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIFadeToBlackLoading();
    virtual void OnShow();
};
}

// FUNCTION: 0x00728190
GUI::GUIFadeToBlackLoading::~GUIFadeToBlackLoading()
{
}
