namespace ECBase {
class ECString;
template<class T> class ECDynArray;
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

namespace SmartData {
class NoMemberLookup;
class IndexedMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class A, class B, class C, class D>
class Attribute {
public:
    Attribute(void* other);
    ~Attribute();
    int pad[7];
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual MessageReceiver* Clone();
    virtual void RegisterClass();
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
    virtual ~MessageObserver();
};
}

namespace SmartData {
class IAttribute;
class NamedMemberLookup;
class PolyB { public: virtual ~PolyB(); };
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
class HashAttr : public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public PolyB {
public:
    int pad[5];
};

class SmartObject : public Messages::MessageObserver,
                    public SmartData::HashAttr {
public:
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const GUIScene& other);
    virtual void OnNotify(void* attribute);
    char pad0[0xC0 - 0x38];
};

class GUIScreenshots : public GUI::GUIScene {
public:
    GUIScreenshots(const GUIScreenshots& other);
    virtual void* GetClassInfo();
    virtual GUIScreenshots* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIScreenshots();
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> listA;
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> listB;
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> listC;
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> listD;
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> listE;
    unsigned char flag14C;
};
}

// FUNCTION: 0x00721A20
GUI::GUIScreenshots::GUIScreenshots(const GUIScreenshots& other)
    : GUIScene(other), listA((void*)&other.listA), listB((void*)&other.listB),
      listC((void*)&other.listC), listD((void*)&other.listD), listE((void*)&other.listE)
{
    flag14C = other.flag14C;
}



