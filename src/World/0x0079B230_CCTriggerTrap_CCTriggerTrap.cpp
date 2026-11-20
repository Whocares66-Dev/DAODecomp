
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
class CGameObject {
public:
    virtual ~CGameObject() {}
    virtual void ov() {}
    int pad[5];
};

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo() { return 0; }
    virtual void* Clone() { return 0; }
    virtual void* RegisterClass() { return 0; }
    int pad;
};
class Observer {
public:
    virtual void OnNotify(void* m) {}
    virtual void ov() {}
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo() { return 0; }
    virtual void* Clone() { return 0; }
    virtual void OnNotify(void* m) {}
};
class Observable {
public:
    virtual void ov0() {}
    virtual void AddObserver(void* o) {}
};
}

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class IAttribute;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class L, class S, class N> class Attribute {
public:
    virtual void FindMember() {}
    virtual void ov() {}
};
class AttrB : public Messages::Observable {
public:
    int pad[13];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrB {
public:
    virtual void* GetClassInfo() { return 0; }
    virtual void* Clone() { return 0; }
    virtual void* RegisterClass() { return 0; }
};
}

class SEffectsHolder {
public:
    virtual ~SEffectsHolder() {}
    virtual void ov() {}
    int pad[3];
};

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual ~CCObject() {}
    virtual void ov() {}
};

class CCTrigger : public CCObject {
public:
    CCTrigger();
    virtual ~CCTrigger() {}
    int pad[(0x510 - 0x80) / 4];
};

class CCTriggerTrap : public CCTrigger {
public:
    CCTriggerTrap();
    virtual void ov() {}
    int trapDetectable;
    int trapDisarmable;
    int trapDetection;
    int trapDisarm;
    int unk520;
};

// FUNCTION: 0x0079B230
CCTriggerTrap::CCTriggerTrap()
{
    trapDetectable = 1;
    trapDisarmable = 1;
    trapDetection = 0;
    trapDisarm = 0;
    unk520 = -1;
}


