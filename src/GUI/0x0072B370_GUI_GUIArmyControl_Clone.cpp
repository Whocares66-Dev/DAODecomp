namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
};
}

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember();
    virtual ~IAttribute();
    virtual bool HasMember();
};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class AttrB {
public:
    virtual ~AttrB();
    int pad;
};

template<class Map, class Lookup, class Storage, class Notify>
class Attribute : public IAttribute, public AttrB {
public:
    virtual void* FindMember();
    virtual ~Attribute();
    int pad[4];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int>>, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    GUIScene(const GUIScene& other);
    int pad[0x22];
};

class GUIArmyControl : public GUI::GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIArmyControl();
    virtual void OnShow();
};
}

// FUNCTION: 0x0072B370
void* GUI::GUIArmyControl::Clone()
{
    return new GUIArmyControl(*this);
}
