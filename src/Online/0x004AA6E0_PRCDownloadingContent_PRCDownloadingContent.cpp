#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
// This vftable uses the named base implementations. Consume the header's
// pure initializers as static constants, retaining the actual virtual methods.
#define HasMember(args) HasMember(args); static const int HasMemberPureMarker
#define GetMemberId(args) GetMemberId(args); static const int GetMemberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"

// These verified snapshots describe overlapping dependencies differently.
// Keep each snapshot intact in a separate scope.
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}
namespace ObserverHeader {
#include "Messages/Observer.h"
}
#define Observer ObservableObserver
#define vector ObservableVector
#include "Messages/Observable.h"
#undef vector
#undef Observer

namespace ECBase {
template<class K> struct ECHashParams : stdext::hash_compare<K> {};
template<class K, class V, class P> class ECHashMap : public stdext::hash_map<K,V,P> {
public:
    int unk28, unk2c;
    ECHashMap() : unk28(0), unk2c(0) {}
};
}
namespace SmartData {
class NoMemberLookup {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
    virtual void* FindMember(unsigned int token);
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
    T value;
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class PRCContent : public SmartData::SmartObject {
public:
    char pad[0xd0 - sizeof(SmartData::SmartObject)];
    virtual ~PRCContent();
};

class PRCDownloadingContent : public PRCContent {
public:
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a0d0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a0e0;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a108;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a118;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a128;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a150;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a178;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1a0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1c8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1f0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a218;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a240;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a250;
    virtual ~PRCDownloadingContent();
};

// FUNCTION: 0x004AA6E0
PRCDownloadingContent::~PRCDownloadingContent() {}
