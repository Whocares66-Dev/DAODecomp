// Candidate for 0x00693D10 TutorialControl::TutorialControl(const TutorialControl&).

class Tutorial;

namespace ECBase {
template <class T>
class ECDynArray;
}

namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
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
    virtual void OnNotify(void* message);
    virtual ~MessageObserver();
};

class Observable {
public:
    virtual void Slot0();
    virtual void AddObserver(void* observer);
    virtual void RemoveObserver(void* observer);
    virtual void NotifyObservers(void* message);
    int pad[13];
};
}

namespace SmartData {
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
    virtual void AddMember();
    virtual void RemoveMember();
    virtual void SetMemberName();
    virtual void GetMemberId();
    virtual void GetMemberName();
    virtual void Slot8();
    virtual void NotifyObservers();
    virtual void SetFromText();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void GetTypeTag();
    virtual void SetFromAttribute();
    virtual void Slot16();
    virtual void CreateMemberIterator();
    virtual void Slot18();
    virtual void GetOwner();
};
}
namespace ECBase {
template <class K> struct ECHashParams {};
template <class K, class V, class P> class ECHashMap;
}
namespace SmartData {
template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(void* other);
    char pad[0x10];
};
template <class T, class S, class N>
class Attribute<T, NamedMemberLookup, S, N> : public IAttribute {
public:
    virtual void FindMember();
    virtual ~Attribute();
    virtual void AddMember();
    virtual void RemoveMember();
    virtual void SetMemberName();
    virtual void GetMemberName();
    virtual void SetFromText();
    virtual void CreateMemberIterator();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttrIface;

class AttrOwner : public AttrIface, public Messages::Observable {
public:
    virtual ~AttrOwner();
};

class SmartObject : public Messages::MessageObserver, public AttrOwner {
public:
    SmartObject(void* unused);
    virtual ~SmartObject();
};

struct NoMemberLookup {};
struct IndexedPointerMemberLookup {};

template <>
class Attribute<ECBase::ECDynArray<Tutorial*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(void* other);
    char pad[0x1c];
};
}

class TutorialControl : public SmartData::SmartObject {
public:
    TutorialControl(const TutorialControl& other);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr74;
    unsigned char b84;
    int i88;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr8c;
    int i9c;
    int ia0;
};

// FUNCTION: 0x00693D10
TutorialControl::TutorialControl(const TutorialControl& other)
    : SmartData::SmartObject(const_cast<TutorialControl*>(&other)),
      attr58((char*)&other + 0x58),
      attr74((char*)&other + 0x74),
      b84(other.b84),
      i88(other.i88),
      attr8c((char*)&other + 0x8c),
      i9c(other.i9c),
      ia0(other.ia0)
{
}
