// Candidate for 0x0079B550 CCTriggerAudioVolume::CCTriggerAudioVolume.

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void vf04();
    int pad[5];
};

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad[1];
};
class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
};
}

namespace ECBase {
template <class T> struct ECHashParams {};
template <class K, class V, class P> struct ECHashMap {};
}
namespace SmartData {
class IAttribute;
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template <class A, class B, class C, class D>
class Attribute {
public:
    virtual void FindMember() {}
    virtual ~Attribute();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttrA;
class AttrB {
public:
    virtual void vfB();
    int pad[13];
};
class AttrHolder : public AttrA, public AttrB {
};
class SmartObject : public Messages::MessageObserver, public AttrHolder {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
};
}

class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
    virtual void vf04();
    int pad[0xF3];
};

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
};

class CCTrigger : public CCObject {
public:
    CCTrigger();
    int pad[0xD0 / 4];
};

class CCTriggerAudioReverb : public CCTrigger {
public:
    CCTriggerAudioReverb();
    int pad[(0x530 - 0x510) / 4];
};

template <class T>
class FixedArray {
public:
    FixedArray(unsigned int count);
    int pad[4];
};

class CCTriggerAudioVolume : public CCTriggerAudioReverb {
public:
    CCTriggerAudioVolume();
    virtual ~CCTriggerAudioVolume();
    float unk530;
    float unk534;
    int unk538[4];
};

// FUNCTION: 0x0079B550
CCTriggerAudioVolume::CCTriggerAudioVolume()
{
    unk530 = 0.0f;
    ((FixedArray<unsigned int>*)unk538)->FixedArray<unsigned int>::FixedArray(0);
    unk534 = 4.0f;
}
