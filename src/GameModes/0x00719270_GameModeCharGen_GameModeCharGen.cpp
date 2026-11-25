#include "Messages/MessageObserver.h"
// This build uses the IAttribute implementations in these two vtable slots.
// Consume the header's pure specifiers as constant initializers.
#include <hash_map>
#define HasMember(parameters) HasMember(parameters); static const int hasMemberPureSpecifier
#define GetMemberId(parameters) GetMemberId(parameters); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

#include "Messages/MessageReceiver.h"

// Keep the headers' private vector models distinct from the standard library.
#include "Messages/Observer.h"

#include "Messages/Observable.h"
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
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}

class GameMode : public SmartData::SmartObject {
public:
    virtual bool AcceptData(void* data);
    virtual ~GameMode();
};

class GameModeCharGen : public GameMode {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeCharGen();
};

// FUNCTION: 0x00719270
GameModeCharGen::~GameModeCharGen() {}
