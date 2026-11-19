// Candidate for 0x0061C9D0 GUI::GUIScene::GUIScene (copy constructor).

namespace ECBase {
struct ECString {
    int pad[1];
};
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x28 / 4];
    Attribute(const Attribute& other);
};

template<>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x10 / 4];
    Attribute(const Attribute& other);
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad[1];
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
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
};

}

namespace SmartData {
class AttributeHashBase {
public:
    virtual void* GetOwner();
};

class AttributeHashInner {
public:
    virtual ~AttributeHashInner();
    int pad[(0x38 - 4) / 4];
};

class SmartObject : public Messages::MessageObserver, public AttributeHashBase, public AttributeHashInner {
public:
    SmartObject(const SmartObject& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

namespace std {
struct wstring {
    int pad0[5];
    unsigned int size;
    int pad1;
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const GUIScene& other);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
    std::wstring name;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> filename;
    int layer;
    unsigned int behaviourMask;
    unsigned int movieFlags;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cached;
    void* system;
    bool shown;
    bool hiddenKept;
    char field_0xBE;
    char field_0xBF;
};
}

// FUNCTION: 0x0061C9D0
GUI::GUIScene::GUIScene(const GUIScene& other)
    : SmartData::SmartObject(other), name(other.name), filename(other.filename),
      layer(other.layer), behaviourMask(other.behaviourMask), movieFlags(other.movieFlags),
      cached(other.cached), system(other.system), shown(other.shown), hiddenKept(other.hiddenKept),
      field_0xBE(other.field_0xBE), field_0xBF(other.field_0xBF)
{
}
