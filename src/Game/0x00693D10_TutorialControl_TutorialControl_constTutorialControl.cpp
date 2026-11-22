// Candidate for 0x00693D10 TutorialControl::TutorialControl(const TutorialControl&).

// The game supplies base implementations for these two slots. Keep the
// signatures from the header while accounting for its pure specifiers.
#define HasMember(arg) HasMember(arg); static const int hasMemberPureSpecifier
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"

// These headers carry their own overlapping declarations of the observer
// bases and vector internals. Keep those header-specific types distinct.
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer

#define MessageReceiver StandaloneMessageReceiver
#include "Messages/MessageReceiver.h"
#undef MessageReceiver

#define Observer StandaloneObserver
#define Observable ObservedObservable
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Observable
#undef Observer
class Tutorial;

namespace ECBase {
template <class T>
class ECDynArray;
}

namespace SmartData {
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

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
    virtual void* FindMember(unsigned int token);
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
typedef Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttrIface;

class AttrOwner : public AttrIface, public Messages::Observable {
public:
    virtual ~AttrOwner();
    int unk28[12];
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
    virtual Messages::ClassInfo* GetClassInfo();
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
