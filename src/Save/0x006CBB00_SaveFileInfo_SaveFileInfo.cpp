#include "ECBase/ECString.h"
// This vtable inherits IAttribute's implementations of these two methods.
// Bind the header's pure specifiers to layout-neutral constants for this TU.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"

// Observable.h has private declarations for its observer and vector dependencies.
#define Observer ObservableObserverView
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer

// The standalone headers describe different views of MessageObserver's bases.
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}
namespace ObserverHeader {
#include "Messages/Observer.h"
}
namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap { int pad[4]; };
}
namespace SmartData {
class NoMemberLookup {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    ~Attribute();
    int pad[sizeof(T) == 4 ? 4 : 10];
};
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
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
    int pad[11];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}
class SaveFileInfo : public SmartData::SmartObject {
public:
    virtual ~SaveFileInfo();
    int unk54[3];
    SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a60, a70;
    SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a80;
    SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> aA8;
    SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> aB8, aE0, a108, a130, a158;
};
// FUNCTION: 0x006CBB00
SaveFileInfo::~SaveFileInfo() {}

