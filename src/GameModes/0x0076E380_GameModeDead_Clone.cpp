// Candidate for 0x0076E380 GameModeDead::Clone.

// The recovered headers carry different declarations for their dependencies.
// Keep each dependency local to the header that describes its layout.
#include "Messages/MessageReceiver.h"
// These two slots have inherited implementations at 0x00407230 and
// 0x00406000. Bind the header's trailing "= 0" to layout-neutral constants
// so the declarations retain their signatures and occupy their original slots.
#define HasMember(parameter) HasMember(parameter); static const int hasMemberPureSpecifier
#define GetMemberId(parameter) GetMemberId(parameter); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include <vector>

#define MessageReceiver MessageObserverReceiverBase
#define Observer MessageObserverNotificationBase
#include "Messages/MessageObserver.h"
#undef Observer
#undef MessageReceiver

#define std ObserverContainers
#define Observable ObservedObject
#include "Messages/Observer.h"
#undef Observable
#undef std

#define std ObservableContainers
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class A, class B, class C>
class Attribute : public IAttribute, public Messages::Observable {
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
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class GameMode : public SmartData::SmartObject {
public:
    GameMode(const GameMode& other);
    virtual bool AcceptData(void* data);
    virtual ~GameMode();
    int pad[(0x84 - sizeof(SmartData::SmartObject)) / 4];
};

class GameModeDead : public GameMode {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeDead();
};

// FUNCTION: 0x0076E380
void* GameModeDead::Clone()
{
    return new GameModeDead(*this);
}
