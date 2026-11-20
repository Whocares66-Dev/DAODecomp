// Candidate for 0x0072AA00 GUI::GUIDebugOptions::~GUIDebugOptions.

class CCCreature;
class ObjectIDArrayMemberLookup;
namespace ECBase {
template<class T> class ECDynArray { public: char pad[0xC]; };
template<class K, class V, class P> class ECHashMap { public: char pad[0x10]; };
template<class K> class ECHashParams { public: char pad[4]; };
}
namespace SmartData {
class IAttribute;
class NoMemberLookup;
class PointerMemberLookup;
class IndexedPointerMemberLookup;
class ObjectIDMemberLookup;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, class L, class S, class N> class Attribute {
public:
    char pad[0x10];
    ~Attribute();
};
}

namespace Messages {
class Observable { public: virtual ~Observable(); };
}
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
    virtual void FindMember();
};
}
namespace Messages {
class MessageReceiver {
public:
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    char observed[0x10];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
};
}

namespace GUI {
class GUIScene : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> {
public:
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
    char pad0[0xC0 - 0x24];
};

class GUIDebugOptions : public GUIScene {
public:
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIDebugOptions();
    virtual void OnShow();
    virtual void Close();
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrC0;
    SmartData::Attribute<CCCreature*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrD0;
    SmartData::Attribute<CCCreature*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrE0;
    SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrF0;
    SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr100;
    SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr110;
    char pad1[0x12C - 0x120];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr12C;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr13C;
    SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr14C;
    SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr15C;
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr16C;
};
}

// FUNCTION: 0x0072AA00
GUI::GUIDebugOptions::~GUIDebugOptions()
{
}

