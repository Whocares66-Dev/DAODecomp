#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "Messages/Observable.h"

namespace ECBase { template<class K> class ECHashParams; template<class K, class V, class P> class ECHashMap; class ECString; }
namespace SmartData {
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class V, class L, class S, class N> class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual int IAttribute::HasMember(unsigned int id);
    virtual unsigned int IAttribute::GetMemberId(void* name);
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
    ~Attribute();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}

class GameMode : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    virtual bool AcceptData(void* data);
};

namespace SmartData { class NoMemberLookup; }

class GameModeCutscene : public GameMode {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeCutscene();
    virtual bool AcceptData(void* data);
    int pad0[31];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> subtitleText;
};

// FUNCTION: 0x00692250
GameModeCutscene::~GameModeCutscene()
{
}
