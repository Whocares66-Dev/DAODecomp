#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

#include "CCObject.h"
#include "CClientExoApp.h"

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D4030
int ClientScriptCommand::GETCURRENTANIMATION(int commandId, int argumentCount)
{
    int anim = 0;
    int obj = -1;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    CCObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        anim = o->GetPlayingAnimation();
    int r = g_VirtualMachine->StackPushInteger(anim);
    return r != 0 ? 0 : -0x27e;
}
