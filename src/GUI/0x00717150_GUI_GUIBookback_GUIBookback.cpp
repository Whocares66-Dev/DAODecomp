// Keep the older observer header's auxiliary declarations separate from the
// canonical MessageObserver bases and the standard library.
#define Observer StandaloneObserver
#define Observable ObserverObservable
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Observable
#undef Observer
#include "Messages/MessageObserver.h"
namespace StandaloneMessageHeaders {
#include "Messages/MessageReceiver.h"
}
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer
// These inherited methods have concrete out-of-line implementations.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L = NoMemberLookup, class S = InternalStorage, class N = ObserverNotification> class Attribute : public IAttribute, public Messages::Observable { public: virtual void* FindMember(unsigned int token); virtual ~Attribute(); 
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
    int unk0C;
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute { public: virtual ~SmartObject(); };
}
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: virtual ~GUIScene(); virtual void OnNotify(void*); char unk2C[0xC0-0x2C]; };
class GUIBookback : public GUIScene { public: virtual ~GUIBookback(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); SmartData::Attribute<bool> attr0C0; SmartData::Attribute<bool> attr0D0; };
}
// FUNCTION: 0x00717150
GUI::GUIBookback::~GUIBookback() {}

