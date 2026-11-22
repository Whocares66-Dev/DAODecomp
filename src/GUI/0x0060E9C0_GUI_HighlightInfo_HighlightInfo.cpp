// The messaging headers carry different private declarations for their dependencies.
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

#include "Messages/MessageReceiver.h"

#define Observer MessageObserverObserver
#define MessageReceiver MessageObserverReceiver
#include "Messages/MessageObserver.h"
#undef MessageReceiver
#undef Observer

// The original vtable inherits concrete implementations of these two methods.
// Consume the header's pure specifiers as static initializers without adding storage.
#define HasMember(arg) HasMember(arg); static const int hasMemberReserved
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdReserved
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
namespace ECBase { template<class K, class V, class P> class ECHashMap {}; template<class K> class ECHashParams {}; }
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {};
class ObserverNotification : public Messages::Observable {};
template<class T, class L, class S, class N> class Attribute : public IAttribute, public N { public: virtual void* FindMember(unsigned int token);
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
    T value; };
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;
class SmartObject : public Messages::MessageObserver, public SmartAttribute { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); int unk2C[11]; };
}
namespace GUI {
class HighlightInfo : public SmartData::SmartObject { public: virtual ~HighlightInfo(); SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk58; SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk68; };
}
// FUNCTION: 0x0060E9C0
GUI::HighlightInfo::~HighlightInfo() {}

