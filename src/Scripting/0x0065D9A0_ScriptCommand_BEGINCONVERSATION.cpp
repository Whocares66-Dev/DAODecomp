#include "CCObject.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

#include "ECBase/ECString.h"

#include "CClientExoApp.h"

// FUNCTION: 0x0065D9A0
int ScriptCommand::BEGINCONVERSATION(int, int argc)
{
    void* objs[2];
    objs[1] = (void*)-1;
    objs[0] = (void*)-1;
    int value = 0;
    ECBase::ECString resource;
    if (argc > 0) {
        if (g_pVirtualMachine->StackPopObject((int *)&objs[0]) == 0)
            return -639;
        if (g_pVirtualMachine->StackPopObject((int *)&objs[1]) == 0)
            return -639;
        if (g_pVirtualMachine->StackPopResource(&resource) == 0)
            return -639;
    }
    ECBase::ECString name(resource);
    name = name.Left(name.find(0x2e, 0));
    if (objs[0] == objs[1])
        objs[0] = (void*)g_clientExoApp->GetControlledCreatureId();
    CCObject* obj = g_clientExoApp->GetObjectById((unsigned)objs[1]);
    if (obj != 0) {
        if ((unsigned char)obj->IsActive()) {
            if (obj->ForScript_IsDead() == 0)
                value = obj->BeginConversation((int)objs[0], &name);
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}
