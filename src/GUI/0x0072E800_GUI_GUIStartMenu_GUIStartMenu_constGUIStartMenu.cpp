namespace ECBase { class ECString { public: int unk0; }; }
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const Attribute& other);
    ~Attribute();
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
    virtual void Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver() {}
    int unk4;
};
class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer() {}
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver() {}
};
}

namespace SmartData {
class AttrBase {
public:
    virtual ~AttrBase();
};
class HashBase {
public:
    virtual ~HashBase();
    int unk4;
};
class SmartObject : public Messages::MessageObserver, public AttrBase, public HashBase {
public:
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const GUIScene& other);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void OnNotify(void* message);
    virtual ~GUIScene();
    int pad[(0xC0 - 0x28) / 4];
};

class GUIStartMenu : public GUIScene {
public:
    GUIStartMenu(const GUIStartMenu& other);
    virtual void GetClassInfo();
    virtual void Clone();
    virtual void RegisterClass();
    virtual ~GUIStartMenu();
    virtual void Close();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> data;
};
}

// FUNCTION: 0x0072E800
GUI::GUIStartMenu::GUIStartMenu(const GUIStartMenu& other)
    : GUIScene(other), data(other.data)
{
}
