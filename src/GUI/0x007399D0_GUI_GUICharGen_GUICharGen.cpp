namespace ECBase {
struct ECString {
    int pad[1];
};
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
template<class T> class ECDynArray {
public:
    int pad[1];
};
}

namespace GUI {
template<class T> class AppearanceSlider;
class AppearanceSliderGroup;
}

namespace SmartData {
class IAttribute;
class NamedMemberLookup {};
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IndexedPointerMemberLookup {};

template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(void* other);
    ~Attribute();
};

template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};

template<>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x10 / 4];
    Attribute(void* other) throw();
    ~Attribute() throw();
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x28 / 4];
    Attribute(void* other);
    ~Attribute();
};

template<>
class Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x1c / 4];
    Attribute(void* other);
    ~Attribute();
};

template<>
class Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float>*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x1c / 4];
    Attribute(void* other);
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
    int pad[1];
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
};
}

namespace SmartData {
class AttributeHashInner {
public:
    virtual ~AttributeHashInner();
    int pad[(0x38 - 4) / 4];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttributeHashInner {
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
    GUIScene(const GUIScene& other);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    char pad[0xc0 - 0x58];
};

class GUICharGenBase : public GUIScene {
public:
    GUICharGenBase(const GUICharGenBase& other) : GUIScene(other), unkC0(other.unkC0) {}
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual void OnShow();
    virtual void Close();
    int unkC0;
};

class IPaperdollLister {
public:
    virtual ~IPaperdollLister();
    virtual void OnPaperdollChanged() = 0;
};

class GUIPaperdoll;

class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    GUICharGen(const GUICharGen& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUICharGen();
    virtual void OnShow();
    virtual void Close();
    virtual void OnPaperdollChanged();
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrC8;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrD8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrE8;
    int unk110;
    int unk114;
    SmartData::Attribute<ECBase::ECDynArray<AppearanceSliderGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr118;
    SmartData::Attribute<ECBase::ECDynArray<AppearanceSlider<float>*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr134;
    int unk150;
};
}

// FUNCTION: 0x007399D0
GUI::GUICharGen::GUICharGen(const GUICharGen& other)
    : GUICharGenBase(other), IPaperdollLister(),
      attrC8((void*)&other.attrC8), attrD8((void*)&other.attrD8), attrE8((void*)&other.attrE8),
      unk110(other.unk110), unk114(other.unk114),
      attr118((void*)&other.attr118), attr134((void*)&other.attr134), unk150(other.unk150)
{
}
