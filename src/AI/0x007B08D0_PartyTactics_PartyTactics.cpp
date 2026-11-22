
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// Candidate for 0x007B08D0 PartyTactics::~PartyTactics.

// PartyTactics inherits concrete implementations of these two slots in this
// build. Keep their header signatures and consume the pure specifiers in
// static constants, which add no instance storage.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
// These recovered headers carry different declarations of their dependencies.
// Keep each embedded declaration local to the header that requires it.
#define Messages ReceiverDeclarations
#include "Messages/MessageReceiver.h"
#undef Messages
#include "Messages/MessageObserver.h"

#define Messages ObserverDeclarations
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Messages

#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer

class PartyTacticEntry;

namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
class IndexedMemberLookup;
class IndexedPointerMemberLookup;

template<class T, class A, class B, class C> class Attribute {
public:
    T value;
    int pad[3];
    ~Attribute();
};

class NamedMemberLookup;
}
namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class PartyTactics : public SmartData::SmartObject {
public:
    int pad0[(0x58 - sizeof(SmartData::SmartObject)) / 4];
    unsigned int ownerId;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> enabled;
    SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> tacticsList;
    SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> presetIdList;
    std::vector<ECBase::ECDynArray<PartyTacticEntry*> > customPresets;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> numCustomSlots;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> presetIndex;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> presetType;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> dirty;

    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~PartyTactics();
    void SetNumTactics(int n);
};

// FUNCTION: 0x007B08D0
PartyTactics::~PartyTactics()
{
    SetNumTactics(0);
}

