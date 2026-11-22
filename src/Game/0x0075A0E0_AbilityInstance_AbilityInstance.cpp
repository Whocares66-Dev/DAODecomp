
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
#include <windows.h>
#undef GetClassInfo
#undef RegisterClass
// MessageObserver.h supplies the receiver and observer ABI used by SmartObject.
#include "Messages/MessageObserver.h"

// The standalone headers also declare private views of their peers and of
// the vector implementation. Keep those views distinct in this TU.
#define Observer ObservableObserverView
#define vector ObservableVectorView
#include "Messages/Observable.h"
#undef vector
#undef Observer

#define Observable ObserverObservableView
#define Observer StandaloneObserver
#define vector ObserverVectorView
#include "Messages/Observer.h"
#undef vector
#undef Observer
#undef Observable

#define MessageReceiver StandaloneMessageReceiver
#include "Messages/MessageReceiver.h"
#undef MessageReceiver

class Ability;

namespace ECBase {
class ECString;
template<class K, class V, class P> class ECHashMap;
template<class K> class ECHashParams;
}

namespace SmartData {
struct NoMemberLookup {};
struct PointerMemberLookup {};
struct ObjectIDMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T> struct AttrSize { enum { value = 0x10 }; };
template<> struct AttrSize<ECBase::ECString> { enum { value = 0x28 }; };

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    char pad[AttrSize<T>::value];
};

class SmartObject;
}


namespace SmartData {
class IAttribute;
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
}
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class AbilityInstance : public SmartData::SmartObject {
public:
    virtual ~AbilityInstance();
    char pad0[0x58 - sizeof(SmartData::SmartObject)];
    SmartData::Attribute<Ability*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> abilityTemplate;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> status;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> isError;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> error;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> isWarning;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> warning;
    SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> sourceItem;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> sourceItemTag;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> sourceItemName;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> refTemplate;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> itemIcon;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> pendingActivation;
    void* cooldownEntry;
};

// FUNCTION: 0x0075A0E0
AbilityInstance::~AbilityInstance()
{
}

