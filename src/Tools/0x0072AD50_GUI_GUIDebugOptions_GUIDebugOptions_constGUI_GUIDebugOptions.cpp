// Candidate for 0x0072AD50 GUI::GUIDebugOptions::GUIDebugOptions(const GUI::GUIDebugOptions&).

class CCCreature;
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
class ObjectIDArrayMemberLookup;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, class L, class S, class N> class Attribute {
public:
    char pad[0x10];
    Attribute(const Attribute& other) throw();
    ~Attribute();
};
template<class T, class L, class S, class N> class Attribute<ECBase::ECDynArray<T>, L, S, N> {
public:
    char pad[0x10];
    Attribute(const Attribute& other);
    ~Attribute();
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
class AttrBase1C {
public:
    virtual ~AttrBase1C();
};
class AttrBase20 {
public:
    virtual ~AttrBase20();
};

class GUIScene : public Messages::MessageObserver, public AttrBase1C, public AttrBase20 {
public:
    GUIScene(const GUIScene& other);
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
    char pad0[0xC0 - 0x24];
};

class GUIDebugOptions : public GUIScene {
public:
    GUIDebugOptions(const GUIDebugOptions& other);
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
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, SmartData::ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr16C;
};
}

// FUNCTION: 0x0072AD50
GUI::GUIDebugOptions::GUIDebugOptions(const GUI::GUIDebugOptions& other)
    : GUI::GUIScene(other),
      attrC0(other.attrC0),
      attrD0(other.attrD0),
      attrE0(other.attrE0),
      attrF0(other.attrF0),
      attr100(other.attr100),
      attr110(other.attr110),
      attr12C(other.attr12C),
      attr13C(other.attr13C),
      attr14C(other.attr14C),
      attr15C(other.attr15C),
      attr16C(other.attr16C)
{
}
