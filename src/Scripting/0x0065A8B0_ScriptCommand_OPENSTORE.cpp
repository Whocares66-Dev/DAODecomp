#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "SmartData/Attribute.h"
#include <windows.h>
#include "CGameObject.h"
#include "OpenStoreMessage.h"

namespace Messages {
bool Send(void* param_1, void* param_2);
}

#include "CClientExoApp.h"





// FUNCTION: 0x0065A8B0
int ScriptCommand::OPENSTORE(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        char* store = (char*)obj->vf50();
        if (store != 0) {
            OpenStoreMessage msg;
            Messages::Send(&msg, store + 0x18);
        }
    }
    return 0;
}






