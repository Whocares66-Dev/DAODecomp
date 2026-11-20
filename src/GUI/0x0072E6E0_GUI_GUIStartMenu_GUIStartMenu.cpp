namespace ECBase { class ECString { public: int unk0; }; template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template <class T, class L, class S, class N>
class Attribute {
public:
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
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup {};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
class HashBase {
public:
    virtual ~HashBase();
    int unk4;
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public HashBase {
public:
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnNotify(void* attribute);
    virtual ~GUIScene();
    int pad[(0xC0 - 0x28) / 4];
};

class GUIStartMenu : public GUIScene {
public:
    virtual void GetClassInfo();
    virtual void Clone();
    virtual void RegisterClass();
    virtual ~GUIStartMenu();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> data;
};
}

// FUNCTION: 0x0072E6E0
GUI::GUIStartMenu::~GUIStartMenu()
{
}

