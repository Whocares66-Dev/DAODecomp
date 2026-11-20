// Candidate for 0x0079B2C0 CCTriggerAreaTransition::CCTriggerAreaTransition.

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(unsigned int id);
    int pad[5];
};

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};

class Observable {
public:
    virtual void vf00();
    virtual void AddObserver(void* o);
    virtual void RemoveObserver(void* o);
    int pad[13];
};
}

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}

namespace SmartData {
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
class IAttribute {
public:
    virtual void FindMember();
};

template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void FindMember();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class EffectsHolder {
public:
    virtual ~EffectsHolder();
    virtual void vf04();
};

class SEffectsHolder : public EffectsHolder {
public:
    int pad[(0x3d0 - 4) / 4];
};

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    CCObject();
    virtual ~CCObject();
    virtual void SetId(unsigned int id);
    virtual void vf04();
};

class CCTrigger : public CCObject {
public:
    CCTrigger();
    virtual ~CCTrigger();
    int pad0[(0x510 - 0x440) / 4];
};

class CCTriggerAreaTransition : public CCTrigger {
public:
    CCTriggerAreaTransition();
    virtual ~CCTriggerAreaTransition();
    unsigned short loadScreenId;
};

// FUNCTION: 0x0079B2C0
CCTriggerAreaTransition::CCTriggerAreaTransition()
{
    this->loadScreenId = 0;
}

