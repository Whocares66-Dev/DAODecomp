namespace ECBase {
class ECString;
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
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

class Observable { public: virtual ~Observable(); };
}

namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
struct NamedMemberLookup;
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
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute {};

}

namespace GUI {

class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const GUIScene& other);
    virtual void OnNotify(void* attribute);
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
