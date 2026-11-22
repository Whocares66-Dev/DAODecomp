// These IAttribute defaults have out-of-line implementations in src/Data/IAttribute.cpp.
// Retain their signatures and slots while treating those defaults as concrete.
#define HasMember(...) HasMember(__VA_ARGS__); static const int HasMemberHasDefault
#define GetMemberId(...) GetMemberId(__VA_ARGS__); static const int GetMemberIdHasDefault
#define NotifyObservers(...) NotifyObservers(__VA_ARGS__); static const int NotifyObserversHasDefault
#define GetTypeTag(...) GetTypeTag(__VA_ARGS__); static const int GetTypeTagHasDefault
#define SetFromAttribute(...) SetFromAttribute(__VA_ARGS__); static const int SetFromAttributeHasDefault
#include "SmartData/IAttribute.h"
#undef HasMember
#undef GetMemberId
#undef NotifyObservers
#undef GetTypeTag
#undef SetFromAttribute
#include "Messages/MessageReceiver.h"

// The MessageObserver header carries independent dependency declarations.
#define MessageReceiver MessageObserverReceiver
#define Observer MessageObserverObserver
#include "Messages/MessageObserver.h"
#undef Observer
#undef MessageReceiver

// Keep the legacy container declarations separate from the standard library.
#define std ObserverContainers
#define Observable ObserverObservable
#include "Messages/Observer.h"
#undef Observable
#undef std

#define std ObservableContainers
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std

namespace ECBase {
class ECString;
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}

namespace SmartData {
struct NamedMemberLookup;
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(void* src);
    int pad[0x28 / 4];
};

template <class L, class S, class N>
class Attribute<bool, L, S, N> {
public:
    Attribute(void* src);
    int pad[0x10 / 4];
};
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual void* CreateMemberIterator();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute {};

}

namespace GUI {

class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const GUIScene& other);
    virtual void OnNotify(void* attribute);
    int pad0[(0xc0 - sizeof(SmartData::SmartObject)) / 4];
};

class GUIItemExamine : public GUIScene {
public:
    GUIItemExamine(const GUIItemExamine& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIItemExamine();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0xC0;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0xE8;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0xF8;
};

}

// FUNCTION: 0x00720180
GUI::GUIItemExamine::GUIItemExamine(const GUIItemExamine& other)
    : GUIScene(other),
      attr0xC0((void*)((char*)&other + 0xc0)),
      attr0xE8((void*)((char*)&other + 0xe8)),
      attr0xF8((void*)((char*)&other + 0xf8))
{
}
