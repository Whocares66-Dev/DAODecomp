#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CSCommandHandler.h"
#include "CommandPool.h"
#include "Command.h"
#include "CDataArrays.h"
#include "CGameEffect.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// Animation::BlendLength 0x00694FE0 is called with the object in ecx (no header declares it yet).
class Animation {
public:
    int BlendLength(int lengthMs, float x);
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
    int pri = obj->GetTopEffectAnimationPriority();
    if (modeSet) {
        if ((unsigned char)obj->IsActive())
            return 0;
        if (obj->deactivationPending != 0)
            obj->ForScript_ClearAllCommands(1, 1);
        obj->SetActive(1);
        if (a != 0 && pri <= 0) {
            obj->Play(a, 1.0f, -1.0f, 1);
            AIMaster* aiMaster = g_clientExoApp->aiMaster;
            CommandPool* pool = (CommandPool *)(aiMaster->commandHandler);
            Command* cmd = pool->New();
            int len = obj->AnimationLength(a);
            int blend = len - ((Animation*)obj)->BlendLength(len, -2.0f);
            CDataArrays* d = new CDataArrays();
            d->SetInteger(0, blend);
            cmd->SetType(0xd);
            cmd->data = d;
            cmd->isStatic = 1;
            obj->AddCommand(cmd, 1, -1);
        }
    }
    if (!modeSet) {
        if (!(unsigned char)obj->IsActive())
            return 0;
        if (a != 0 && pri <= 0) {
            AIMaster* aiMaster = g_clientExoApp->aiMaster;
            CommandPool* pool = (CommandPool *)(aiMaster->commandHandler);
            Command* cmd = pool->New();
            CDataArrays* d = new CDataArrays();
            d->SetInteger(0, a);
            cmd->SetType(0xe);
            cmd->data = d;
            cmd->isStatic = 1;
            obj->AddCommand(cmd, 1, -1);
            obj->deactivationPending = 1;
            obj->SetObjectInteractive(0);
        } else {
            obj->SetActive(0);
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
            obj->AddEffect(eff);
        }
    }
    return 0;
}

