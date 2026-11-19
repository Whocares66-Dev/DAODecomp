// Candidate for 0x00720080 GUI::GUIItemExamine::~GUIItemExamine.

namespace ECBase {
class ECString;
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual Messages::MessageReceiver* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad4;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
};

class AttributeBase {
public:
    virtual void Slot0();
};

class AttributeTail {
public:
    virtual void Slot0();
};
}

namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual ~Attribute();
    int pad[(0x28 - 4) / 4];
};

template <class L, class S, class N>
class Attribute<bool, L, S, N> {
public:
    virtual ~Attribute();
    int pad[(0x10 - 4) / 4];
};
}

namespace GUI {

class GUIScene : public Messages::MessageObserver, public Messages::AttributeBase, public Messages::AttributeTail {
public:
    virtual ~GUIScene();
    virtual void OnShow(void* attribute);
    virtual void OnNotify(void* message);
    int pad0[(0xc0 - 0x24) / 4];
};

class GUIItemExamine : public GUIScene {
public:
    virtual void* GetClassInfo();
    virtual GUIItemExamine* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIItemExamine();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0xC0;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0xE8;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0xF8;
};

}

// FUNCTION: 0x00720080
GUI::GUIItemExamine::~GUIItemExamine()
{
}
