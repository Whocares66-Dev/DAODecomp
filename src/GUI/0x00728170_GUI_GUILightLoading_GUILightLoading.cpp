// IAttribute.cpp supplies these base implementations. Retain their header
// signatures but bind the trailing "= 0" to a static constant so MSVC
// emits the inherited function addresses in the derived vtable.
#define HasMember(arg) HasMember(arg); static const int hasMemberSpecifier
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"

// These standalone headers include alternate definitions of the receiver
// and observer already defined by MessageObserver.h.
namespace ObserverHeader {
#include "Messages/Observer.h"
}
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}

// Keep Observable in Messages while isolating its helper types.
#define std ObservableVectorTypes
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std
namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}

namespace SmartData {

class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class A, class B, class C> class Attribute : public IAttribute, public Messages::Observable {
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
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute {
public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject();
};
}
namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
 virtual void OnShow(); virtual void Close(); virtual void Hide();
 virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUIScene(); virtual void OnNotify(void*);
};
class GUILightLoading : public GUIScene {
public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUILightLoading();
};
}
// FUNCTION: 0x00728170
GUI::GUILightLoading::~GUILightLoading() {}



