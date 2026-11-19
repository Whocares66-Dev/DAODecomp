// Candidate for 0x007E9860 CCVisualEffect::CCVisualEffect.

class CGameObject {
public:
    virtual ~CGameObject();
    int pad0[5];
};

namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    int pad0[1];
};
}

namespace Messages {
class MessageObserver {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    int pad0[4];
};
}

class VBase34 {
public:
    virtual void a0();
};

class VBase38 {
public:
    virtual void a0();
    int pad0[0x38 / 4 - 1];
};

class VBase70 {
public:
    virtual void a0();
    int pad0[(0x440 - 0x70) / 4 - 1];
};

class CCObject : public CGameObject, public SmartData::SmartObject, public Messages::MessageObserver, public VBase34, public VBase38, public VBase70 {
public:
    CCObject(int a, int b);
    bool CreateAnimBase(int arg);
};

class CCVisualEffect : public CCObject {
public:
    unsigned char crustBound;
    int phase;
    int placement;
    int row;
    unsigned int owner;
    unsigned int crustTarget;
    void* durationSound;
    CCVisualEffect(unsigned int ownerId);
};

// FUNCTION: 0x007E9860
CCVisualEffect::CCVisualEffect(unsigned int ownerId)
    : CCObject(0x12, ownerId)
{
    owner = ownerId;
    crustTarget = 0xffffffff;
    crustBound = 0;
    row = 0;
    phase = 0;
    durationSound = 0;
    CreateAnimBase(0x10);
}
