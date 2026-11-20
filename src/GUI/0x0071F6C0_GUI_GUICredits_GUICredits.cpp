// Candidate for 0x0071F6C0 GUI::GUICredits::~GUICredits.

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace ECBase {
class ECString;
template <class T> struct ECHashParams {};
template <class K, class V, class P> struct ECHashMap { int d[4]; };
}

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
    virtual void OnNotify(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int o[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
};
}

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
struct NamedMemberLookup {};
struct IAttribute;

template<class T> struct AttrSize { enum { words = 10 }; };
template<> struct AttrSize<unsigned int> { enum { words = 4 }; };

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    int pad[AttrSize<T>::words];
};

template <>
class Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBaseA;

class AttrBaseB {
public:
    virtual ~AttrBaseB();
};

class SmartObject : public Messages::MessageObserver, public AttrBaseA, public AttrBaseB {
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
    virtual void OnNotify(void* attribute);
    virtual ~GUIScene();
    char pad[0xc0 - 0x24];
};

class GUICredits : public GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUICredits();
    virtual void OnShow();
    virtual void Close();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrString;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrUInt;
    std::wstring credits;
};
}

// FUNCTION: 0x0071F6C0
GUI::GUICredits::~GUICredits()
{
}
