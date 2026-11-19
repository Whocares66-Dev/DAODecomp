// Candidate for 0x00733CB0 GUI::GUILevelUp::GUILevelUp(const GUILevelUp&). Check: python tools/daocheck.py <this file>

namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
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
}

namespace SmartData {
class Interface1C {
public:
    virtual void Slot0();
};
class Interface20 {
public:
    virtual void Slot0();
};
}

namespace GUI {

class GUIScene : public Messages::MessageReceiver, public Messages::Observer,
                 public SmartData::Interface1C, public SmartData::Interface20 {
public:
    GUIScene(const GUIScene& src);
    virtual void OnNotified(void* message);
    char pad[0xCC - 0x30];
};

class GUICharGenBase : public GUIScene {
public:
    GUICharGenBase(const GUICharGenBase& src) : GUIScene(src) { field0xC0 = src.field0xC0; }
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual void OnShow();
    virtual void Close();
    int field0xC0;
};

class GUILevelUp : public GUICharGenBase {
public:
    GUILevelUp(const GUILevelUp& src);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUILevelUp() {}
    virtual void Slot0() {}
};

}

// FUNCTION: 0x00733CB0
GUI::GUILevelUp::GUILevelUp(const GUILevelUp& src) : GUICharGenBase(src)
{
}
