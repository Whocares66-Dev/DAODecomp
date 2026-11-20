// Candidate for 0x007B0F70 PartyTactics::PartyTactics(const PartyTactics&).

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad0;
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
    virtual void RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(const vector& other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class PartyTacticEntry;

namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
template<class T> class ECDynArray {
public:
    int pad[4];
};
}

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
class IndexedMemberLookup;
class IndexedPointerMemberLookup;

template<class T, class A, class B, class C> class Attribute {
public:
    Attribute(void* other);
    ~Attribute();
    T value;
    int pad[3];
};

template<> class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(void* other) throw();
    ~Attribute();
    bool value;
    int pad[3];
};

template<> class Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(void* other) throw();
    ~Attribute();
    int value;
    int pad[3];
};

class IAttribute;
class NamedMemberLookup;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};

class AttrB {
public:
    virtual ~AttrB();
    int pad;
};

class AttrBase : public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrB {
public:
    virtual ~AttrBase();
};

class SmartObject : public Messages::MessageObserver, public AttrBase {
public:
    SmartObject(const SmartObject& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class PartyTactics : public SmartData::SmartObject {
public:
    PartyTactics(const PartyTactics& other);
    int pad0[(0x58 - sizeof(SmartData::SmartObject)) / 4];
    unsigned int ownerId;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> enabled;
    SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> tacticsList;
    SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> presetIdList;
    std::vector<ECBase::ECDynArray<PartyTacticEntry*>> customPresets;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> numCustomSlots;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> presetIndex;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> presetType;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> dirty;

    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~PartyTactics();
};

// FUNCTION: 0x007B0F70
PartyTactics::PartyTactics(const PartyTactics& other)
    : SmartData::SmartObject(other),
      ownerId(other.ownerId),
      enabled((void*)&other.enabled),
      tacticsList((void*)&other.tacticsList),
      presetIdList((void*)&other.presetIdList),
      customPresets(other.customPresets),
      numCustomSlots((void*)&other.numCustomSlots),
      presetIndex((void*)&other.presetIndex),
      presetType((void*)&other.presetType),
      dirty((void*)&other.dirty)
{
}

