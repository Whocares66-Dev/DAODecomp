namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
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

class MessageObserver : public Messages::MessageReceiver, public Messages::Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

class AttrRootA {
public:
    virtual ~AttrRootA() {}
};

class AttrRootB {
public:
    virtual ~AttrRootB() {}
    int pad4;
};

class AttrRoot : public AttrRootA, public AttrRootB {
public:
    virtual ~AttrRoot() {}
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute {
public:
    int pad0[4];
    ~Attribute();
};

class SmartObject : public Messages::MessageObserver, public AttrRoot {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class MapTravelPoint : public SmartData::SmartObject {
public:
    virtual ~MapTravelPoint();
    int pad0[(0x58 - 0x28) / 4];
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> x;   // +0x58
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> y;   // +0x68
};

// FUNCTION: 0x007C56E0
MapTravelPoint::~MapTravelPoint()
{
}
