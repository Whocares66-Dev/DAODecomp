// Candidate for 0x0072AD50 GUI::GUIDebugOptions::GUIDebugOptions(const GUI::GUIDebugOptions&).

// These headers carry overlapping declarations from different reconstructions.
// Keep the MessageObserver inheritance chain and the full Observable definition.
namespace ReceiverDeclarations {
#include "Messages/MessageReceiver.h"
}
#include "Messages/MessageObserver.h"
// IAttribute.cpp defines these inherited defaults. In this translation unit
// they must occupy concrete vtable slots. Consume the header's pure specifier
// as a static constant initializer, without adding instance data.
#define HasMember(id) HasMember(id); static const int hasMemberDefault
#define GetMemberId(name) GetMemberId(name); static const int memberIdDefault
#define NotifyObservers() NotifyObservers(); static const int notifyDefault
#define GetTypeTag() GetTypeTag(); static const int typeTagDefault
#define SetFromAttribute(other) SetFromAttribute(other); static const int setFromAttributeDefault
#include "SmartData/IAttribute.h"
#undef SetFromAttribute
#undef GetTypeTag
#undef NotifyObservers
#undef GetMemberId
#undef HasMember

#define Observer ObservableObserverDeclaration
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer

#define Messages ObserverDeclarations
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Messages

class CCCreature;
class ObjectIDArrayMemberLookup;
namespace ECBase {
template<class K, class V, class P> class ECHashMap { public: char pad[0x10]; };
template<class K> class ECHashParams { public: char pad[4]; };
}
namespace SmartData {
class NoMemberLookup;
class PointerMemberLookup;
class IndexedPointerMemberLookup;
class ObjectIDMemberLookup;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, class L, class S, class N> class Attribute {
public:
    char pad[0x10];
    Attribute(const Attribute& other) throw();
    ~Attribute();
};
template<class T, class L, class S, class N> class Attribute<ECBase::ECDynArray<T>, L, S, N> {
public:
    char pad[0x10];
    Attribute(const Attribute& other);
    ~Attribute();
};
}

namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
    virtual void* FindMember(unsigned int token);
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
}
namespace GUI {
class GUIScene : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> {
public:
    GUIScene(const GUIScene& other);
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
    char pad0[0xC0 - 0x28];
};

class GUIDebugOptions : public GUIScene {
public:
    GUIDebugOptions(const GUIDebugOptions& other);
    virtual Messages::ClassInfo* GetClassInfo();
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
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr16C;
};
}

// FUNCTION: 0x0072AD50
GUI::GUIDebugOptions::GUIDebugOptions(const GUI::GUIDebugOptions& other)
    : GUI::GUIScene(other),
      attrC0(other.attrC0),
      attrD0(other.attrD0),
      attrE0(other.attrE0),
      attrF0(other.attrF0),
      attr100(other.attr100),
      attr110(other.attr110),
      attr12C(other.attr12C),
      attr13C(other.attr13C),
      attr14C(other.attr14C),
      attr15C(other.attr15C),
      attr16C(other.attr16C)
{
}
