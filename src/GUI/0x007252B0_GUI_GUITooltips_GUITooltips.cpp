namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    int pad[4];
};
}

namespace ECBase {
class ECString {
public:
    int pad;
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual ~MessageReceiver();
    int pad;
};
class Observer {
public:
    virtual void OnNotified(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    char pad[0x10];
};
}

namespace SmartData {
class Attr1C {
public:
    virtual ~Attr1C();
};
class Attr20 {
public:
    virtual ~Attr20();
    char pad[0xA0 - 4];
};
}

namespace GUI {
class GUIScene : public Messages::MessageReceiver, public Messages::Observer, public SmartData::Attr1C, public SmartData::Attr20 {
public:
    virtual void OnNotified(void* message);
    virtual ~GUIScene();
};

class GUITooltips : public GUI::GUIScene {
public:
    virtual ~GUITooltips();

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0C0;
    char pad0D0[0x18];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0E8;
    char pad0F8[0x18];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr110;
    char pad120[0x18];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr138;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr148;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr158;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr168;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr178;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr188;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr198;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr1A8;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr1B8;
};
}

// FUNCTION: 0x007252B0
GUI::GUITooltips::~GUITooltips() {}
