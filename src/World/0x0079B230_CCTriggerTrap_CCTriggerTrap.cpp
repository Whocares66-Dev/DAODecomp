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

namespace SmartData {
class AttrA {
public:
    virtual void ov() {}
};
class AttrB : public Messages::Observable {
public:
    int pad[13];
};
class SmartObject : public Messages::MessageObserver, public AttrA, public AttrB {
public:
    virtual void* GetClassInfo() { return 0; }
    virtual void* Clone() { return 0; }
    virtual void* RegisterClass() { return 0; }
};
}

class SEffectsHolderStub {
public:
    virtual ~SEffectsHolderStub() {}
    virtual void ov() {}
    int pad[3];
};

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolderStub {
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
