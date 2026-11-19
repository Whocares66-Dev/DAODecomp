// Candidate for 0x0072EFB0 GUI::GUIWorldMap::Clone.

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

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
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
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class AttrStandIn1C {
public:
    virtual ~AttrStandIn1C();
};

class AttrStandIn20 {
public:
    virtual ~AttrStandIn20();
    int value;
};

class SmartObject : public Messages::MessageObserver, public AttrStandIn1C, public AttrStandIn20 {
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
    GUIScene(const GUIScene& other);
    virtual void* OnShow();
    virtual void* Close();
    virtual void* Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    int pad28[(0x58 - 0x28) / 4];
};

class GUIWorldMap : public GUI::GUIScene {
public:
    GUIWorldMap(const GUIWorldMap& other) : GUIScene(other) {}
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIWorldMap();
    virtual void* Close();
    int pad58[(0xC0 - 0x58) / 4];
};
}

// FUNCTION: 0x0072EFB0
void* GUI::GUIWorldMap::Clone()
{
    return new GUIWorldMap(*this);
}
