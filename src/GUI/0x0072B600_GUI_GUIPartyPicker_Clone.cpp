// Candidate for 0x0072B600 GUI::GUIPartyPicker::Clone.

namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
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
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace Messages { class Observable { public: virtual ~Observable(); int unk4; }; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;

class SmartObject : public Messages::MessageObserver, public ObjectAttribute {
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
    int pad0[(0xC0 - 0x28) / 4];
};

class GUIPartyPicker : public GUI::GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIPartyPicker();
    virtual void OnShow();
    virtual void Close();
    __forceinline GUIPartyPicker(const GUIPartyPicker& other) : GUIScene(other) { unkC0 = other.unkC0; }
    unsigned char unkC0;
};
}

// FUNCTION: 0x0072B600
void* GUI::GUIPartyPicker::Clone()
{
    return new GUIPartyPicker(*this);
}

