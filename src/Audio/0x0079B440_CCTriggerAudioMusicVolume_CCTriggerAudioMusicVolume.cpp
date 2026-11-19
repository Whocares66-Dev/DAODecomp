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
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class AttrA {
public:
    virtual ~AttrA();
};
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
