// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// Candidate for 0x0079B440 CCTriggerAudioMusicVolume::CCTriggerAudioMusicVolume.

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
class Observable { public: virtual ~Observable(); int pad[13]; };
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
};
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
};
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class U, class V, class W> class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void FindMember();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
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

class CCTriggerAudioMusicVolume : public CCTrigger {
public:
    CCTriggerAudioMusicVolume();
    virtual ~CCTriggerAudioMusicVolume();
    virtual void SaveToStruct(void* blockRef);
    virtual int ReadFields(void* gff, void* gffStruct, int mode);
    virtual bool LoadFromStruct(void* blockRef);
    virtual int Load(void* a, void* b, void* c);
    virtual int GetDataClass();
    virtual void vf1CC();
    virtual void vf1DC();
    virtual void OnEnter(bool controlled);
    virtual void OnExit(bool controlled);
    int unk510;
    int unk514;
    float unk518;
    float unk51C;
    unsigned char unk520;
};

// FUNCTION: 0x0079B440
CCTriggerAudioMusicVolume::CCTriggerAudioMusicVolume()
{
    unk518 = 0.0f;
    unk510 = 0;
    unk51C = 0.0f;
    unk514 = 0;
    unk520 = 0;
}




