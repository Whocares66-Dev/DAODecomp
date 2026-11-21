// Candidate for 0x0072AFC0 GUI::GUIDebugOptions::GUIDebugOptions().

class CCCreature;
class TestMessage;

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T> class vector {
public:
    int pad[6];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
}

namespace ECBase {
template<class T> class ECDynArray { public: char pad[0xC]; };
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

namespace SmartData {
class IAttribute;
class NamedMemberLookup;
class NoMemberLookup;
class PointerMemberLookup;
class IndexedPointerMemberLookup;
class ObjectIDMemberLookup;
class ObjectIDArrayMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, class L, class S, class N> class Attribute {
public:
    int pad[4];
    Attribute(const T& value) throw();
    ~Attribute() throw();
};

template<class T, class L, class S, class N> class Attribute<ECBase::ECDynArray<T>, L, S, N> {
public:
    int pad[4];
    Attribute(const std::vector<T>& value);
    ~Attribute();
};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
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
class AttrBase20 {
public:
    virtual ~AttrBase20();
};

class GUIScene : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public AttrBase20 {
public:
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int b, unsigned int flags);
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
    char pad0[0xC0 - 0x24];
};

class GUIDebugOptions : public GUIScene {
public:
    GUIDebugOptions();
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

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x0072AFC0
GUI::GUIDebugOptions::GUIDebugOptions()
    : GUI::GUIScene(L"DebugOptions", L"DebugOptions", 8, 0, 0),
      attrC0(false),
      attrD0((CCCreature*)0),
      attrE0((CCCreature*)0),
      attrF0((CCCreature*)0),
      attr100((CCCreature*)0),
      attr110(std::vector<CCCreature*>(0)),
      attr12C(0u),
      attr13C(0u),
      attr14C(0u),
      attr15C(0u),
      attr16C(std::vector<unsigned int>(0))
{
    MessageFactoryRegistry::Get()->RegisterText<TestMessage>(L"TestMessage");
}

