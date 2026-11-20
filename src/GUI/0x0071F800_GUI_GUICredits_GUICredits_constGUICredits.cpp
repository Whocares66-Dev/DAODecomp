namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
}

namespace ECBase {
class ECString;
template<class T> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
}

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
class NamedMemberLookup;
class IAttribute;

template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const Attribute& other) throw();
    ~Attribute();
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
    int pad0;
};
class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    char pad0[0x10];
};
}

namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttrBaseA;
class AttrBaseB {
public:
    virtual ~AttrBaseB();
};
}

namespace GUI {

class GUIScene : public Messages::MessageReceiver, public Messages::Observer, public SmartData::AttrBaseA, public SmartData::AttrBaseB {
public:
    char pad0[0xc0 - 0x24];
    GUIScene(const GUIScene& other);
    virtual void OnNotify(void* message);
};

class GUICredits : public GUIScene {
public:
    GUICredits(const GUICredits& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUICredits();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> data0c0;
    char pad1[0x27];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> data0e8;
    char pad2[0xf];
    std::wstring name0f8;
};

}

// FUNCTION: 0x0071F800
GUI::GUICredits::GUICredits(const GUICredits& other)
    : GUIScene(other), data0c0(other.data0c0), data0e8(other.data0e8), name0f8(other.name0f8)
{
}
