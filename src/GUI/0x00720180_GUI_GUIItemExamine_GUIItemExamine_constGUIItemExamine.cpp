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
    virtual void OnNotified(void* message);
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
    Attribute(void* src);
    int pad[0x28 / 4];
};

template <class L, class S, class N>
class Attribute<bool, L, S, N> {
public:
    Attribute(void* src);
    int pad[0x10 / 4];
};
}

namespace GUI {

class GUIScene : public Messages::MessageObserver, public Messages::AttributeBase, public Messages::AttributeTail {
public:
    GUIScene(const GUIScene& other);
    virtual void OnNotified(void* attribute);
    int pad0[(0xc0 - 0x24) / 4];
};

class GUIItemExamine : public GUIScene {
public:
    GUIItemExamine(const GUIItemExamine& other);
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

// FUNCTION: 0x00720180
GUI::GUIItemExamine::GUIItemExamine(const GUIItemExamine& other)
    : GUIScene(other),
      attr0xC0((void*)((char*)&other + 0xc0)),
      attr0xE8((void*)((char*)&other + 0xe8)),
      attr0xF8((void*)((char*)&other + 0xf8))
{
}
