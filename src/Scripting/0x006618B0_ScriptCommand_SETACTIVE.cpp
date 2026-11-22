// Isolate the independent helper declarations carried by each verified header.
#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <windows.h>
#undef small
#define CDataArrays CommandDataArrays
#include "Command.h"
#undef CDataArrays
#define Template EffectsTemplate
#define CGameEffect HolderGameEffect
#define vector EffectsVector
#include "EffectsHolder.h"
#undef vector
#undef CGameEffect
#undef Template
#define CDataArrays SEffectDataArrays
#define CGameEffect SEffectGameEffect
#define Stub SEffectStub
#define EffectList SEffectList
#define vector SEffectVector
#define EffectMatcher SEffectMatcher
#define EffectMatcherVector SEffectMatcherVector
#define EffectsHolder SEffectBase
#include "SEffectsHolder.h"
#undef EffectsHolder
#undef EffectMatcherVector
#undef EffectMatcher
#undef vector
#undef EffectList
#undef Stub
#undef CGameEffect
#undef CDataArrays
#define Command PoolCommand
#define vector PoolVector
#include "CommandPool.h"
#undef vector
#undef Command
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CDataArrays {
public:
    CDataArrays();
    int pad[8];
    void SetInteger(int index, int value);
};

class CGameEffect : public CDataArrays {
public:
    CGameEffect(int kind);
    int padEffect[2];
    int durationType;
    int duration;
    int pad2[(0x7c - 0x30) / 4];
    static void SetCreatorFromObjectId(CGameEffect* effect, int creatorId);
};

class Animation {
public:
    int BlendLength(int lengthMs, float x);
};



class AIMaster {
public:
    int pad[0x6c / 4];
    CommandPool* commandHandler;
};


class CCObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(int id, float start, float speed, int flag);
    virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC();
    virtual void vfE0(); virtual void vfE4(); virtual void vfE8(); virtual void vfEC();
    virtual void vfF0(); virtual void vfF4(); virtual void vfF8(); virtual void vfFC();
    virtual void vf100(); virtual void vf104(); virtual void vf108(); virtual void vf10C();
    virtual void vf110(); virtual void vf114(); virtual void vf118(); virtual void vf11C();
    virtual void vf120(); virtual void vf124(); virtual void vf128(); virtual void vf12C();
    virtual void vf130(); virtual void vf134(); virtual void vf138(); virtual void vf13C();
    virtual void vf140(int active);
    char pad0[0x70 - 4];
    unsigned char holder[4];
    char pad1[0x421 - 0x74];
    unsigned char deactivationPending;
    void ForScript_ClearAllCommands(int a, int b);
    int AddCommand(Command* arg, int where, int param3);
    void SetObjectInteractive(unsigned char value);
    int AnimationLength(int id);
};

class CClientExoApp {
public:
    int pad[0x1ac / 4];
    AIMaster* aiMaster;
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETACTIVE(int, int argc);
};

// FUNCTION: 0x006618B0
int ScriptCommand::SETACTIVE(int, int argc)
{
    int mode = 0;
    unsigned int objectId;
    if (g_pVirtualMachine->StackPopObject((int*)&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return -639;
    int a = 0;
    if (argc >= 3) {
        if (g_pVirtualMachine->StackPopInteger(&a) == 0)
            return -639;
    }
    int b = 0;
    if (argc >= 4) {
        if (g_pVirtualMachine->StackPopInteger(&b) == 0)
            return -639;
    }
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj == 0)
        return 0;
    bool modeSet = mode != 0;
    int pri = ((EffectsHolder*)obj->holder)->GetTopEffectAnimationPriority();
    SEffectsHolder* holder = (SEffectsHolder*)obj->holder;
    if (modeSet) {
        if ((unsigned char)holder->IsActive())
            return 0;
        if (obj->deactivationPending != 0)
            obj->ForScript_ClearAllCommands(1, 1);
        obj->vf140(1);
        if (a != 0 && pri <= 0) {
            obj->vfB0(a, 1.0f, -1.0f, 1);
            AIMaster* aiMaster = g_clientExoApp->aiMaster;
            CommandPool* pool = aiMaster->commandHandler;
            Command* cmd = (Command*)pool->New();
            int len = obj->AnimationLength(a);
            int blend = len - ((Animation*)obj)->BlendLength(len, -2.0f);
            CDataArrays* d = new CDataArrays();
            d->SetInteger(0, blend);
            cmd->SetType(0xd);
            cmd->data = (CommandDataArrays*)d;
            cmd->isStatic = 1;
            obj->AddCommand(cmd, 1, -1);
        }
    }
    if (!modeSet) {
        if (!(unsigned char)holder->IsActive())
            return 0;
        if (a != 0 && pri <= 0) {
            AIMaster* aiMaster = g_clientExoApp->aiMaster;
            CommandPool* pool = aiMaster->commandHandler;
            Command* cmd = (Command*)pool->New();
            CDataArrays* d = new CDataArrays();
            d->SetInteger(0, a);
            cmd->SetType(0xe);
            cmd->data = (CommandDataArrays*)d;
            cmd->isStatic = 1;
            obj->AddCommand(cmd, 1, -1);
            obj->deactivationPending = 1;
            obj->SetObjectInteractive(0);
        } else {
            obj->vf140(0);
        }
    }
    if (b != 0 && a != 0 && pri <= 0) {
        CGameEffect* eff = new CGameEffect(4);
        if (eff != 0) {
            int duration = 0;
            int type;
            if (a != 0) {
                duration = obj->AnimationLength(a);
                type = 2;
            } else {
                type = 1;
            }
            eff->durationType = type;
            eff->SetInteger(0, b);
            eff->duration = duration;
            CGameEffect::SetCreatorFromObjectId(eff, objectId);
            holder->AddEffect(eff);
        }
    }
    return 0;
}

