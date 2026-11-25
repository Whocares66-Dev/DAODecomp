#include "Messages/MessageObserver.h"
// This vftable uses the named base implementations. Consume the header's
// pure initializers as static constants, retaining the actual virtual methods.
#define HasMember(args) HasMember(args); static const int HasMemberPureMarker
#define GetMemberId(args) GetMemberId(args); static const int GetMemberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

#include "Messages/MessageReceiver.h"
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
    virtual void AddMember(unsigned int,void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*,unsigned int);

    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class GameMode : public SmartData::SmartObject {
public:
    virtual bool AcceptData(void* data);
    virtual ~GameMode();
};

class GameModeFlyCam : public GameMode {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeFlyCam();
};

// FUNCTION: 0x0076D400
GameModeFlyCam::~GameModeFlyCam() {}
