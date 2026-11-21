typedef int (__thiscall *DestroyFn)(void* self, int param);
typedef void (__thiscall *SetLocationFn)(void* self, void* area, void* pos, int z);

class CScriptEvent {
public:
    CScriptEvent();
    char pad0[0x20];
    int f20;
    int f24;
    char pad1[0x50 - 0x28];
};

class CDataArrays {
public:
    void SetObject(int index, void* obj);
    void SetInteger(int index, int value);
};

class CCArea;

struct Vec4f {
    float x, y, z, w;
};

class CCObject {
public:
    char pad0[0x120];
    Vec4f position;
    CCArea* Area();
    void RunEventScript(CScriptEvent* ev);
    int StepCommands(unsigned __int64 t);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class Clock {
public:
    static unsigned __int64 Microseconds();
};

class ObjectTimer {
public:
    char pad0[8];
    unsigned int unk8;
    void Update();
};

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class SEffectsHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void UpdateEffects();
};

class CCAreaOfEffectObject {
public:
    char pad0[0x118];
    unsigned int attachedToId;
    char pad1[0x2b8 - 0x11c];
    ObjectTimer* objectTimer;
    char pad2[0x4ac - 0x2bc];
    volatile unsigned int creatorId;
    char pad3[0x4b8 - 0x4b0];
    unsigned int durationMs;
    unsigned char durationType;
    char pad4[0x4c4 - 0x4bd];
    int placeAtOwnerPending;
    char pad5[0x4d4 - 0x4c8];
    int abilityId;
    bool heartbeatPending;
    int Update();
};

// FUNCTION: 0x007E4AF0
int CCAreaOfEffectObject::Update()
{
    if (this->placeAtOwnerPending != 0 && this->attachedToId != 0xffffffff) {
        CCObject* owner = (CCObject*)g_clientExoApp->GetObjectById(this->attachedToId);
        if (owner != 0) {
            void** vt = *(void***)this;
            ((SetLocationFn)vt[0xf8 / 4])(this, owner->Area(), &owner->position, 0);
            this->placeAtOwnerPending = 0;
        }
    }
    if (this->heartbeatPending) {
        this->heartbeatPending = false;
        CScriptEvent* ev = new CScriptEvent();
        ev->f20 = 0x4a;
        ev->f24 = (int)this->creatorId;
        ((CDataArrays*)ev)->SetObject(0, ((SmartData::Attribute*)((char*)this + 4))->Get());
        ((CDataArrays*)ev)->SetInteger(0, this->abilityId);
        ((CCObject*)this)->RunEventScript((CScriptEvent*)&ev);
    }
    unsigned __int64 t = Clock::Microseconds();
    this->objectTimer->Update();
    if (this->durationType == 2) {
        unsigned int r = this->objectTimer->unk8;
        if (this->durationMs <= r) {
            return ((DestroyFn)(*(void***)this)[0x198 / 4])(this, 0);
        }
        this->durationMs = this->durationMs - r;
    }
    ((SEffectsHolder*)((char*)this + 0x70))->UpdateEffects();
    return ((CCObject*)this)->StepCommands(t);
}

