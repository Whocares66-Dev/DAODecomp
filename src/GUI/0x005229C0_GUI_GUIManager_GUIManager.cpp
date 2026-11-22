// The named lookup table inherits concrete IAttribute implementations for
// these two slots. Keep their original signatures and vtable positions.
#undef RegisterClass
#define HasMember(id) HasMember(id); static const int hasMemberPureMarker
#define GetMemberId(name) GetMemberId(name); static const int memberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageReceiver.h"

// The reconstructed headers provide different views of shared dependencies.
// Keep each embedded view distinct from the owning header's declaration.
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer

#define Observable ObserverObservable
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Observable

#define MessageReceiver MessageObserverReceiver
#define Observer MessageObserverBase
#include "Messages/MessageObserver.h"
#undef Observer
#undef MessageReceiver

namespace ECBase { template<class K, class V, class P> class ECHashMap {}; template<class K> class ECHashParams {}; }
namespace SmartData {
class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute;
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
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
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    int pad[12];
};
class SmartObject : public Messages::MessageObserver, public ObjectAttribute {
public:
    SmartObject();
    virtual void* GetOwner();
};
}
namespace GUI { class GUIManager : public SmartData::SmartObject { public: GUIManager(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUIManager(); }; }
// FUNCTION: 0x005229C0
GUI::GUIManager::GUIManager() {}
