#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"
#include "CGameObject.h"
#include "ResRef.h"
#include "ECBase/ECString.h"

static __forceinline ResRef CopyResRef(const void* p)
{
    return *reinterpret_cast<const ResRef*>(p);
}

// FUNCTION: 0x006D73F0
int ClientScriptCommand::GETRESREF(int, int)
{
    ECBase::ECString result;
    int objId;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        if (obj->vf18() != 0) {
            result = *reinterpret_cast<ECBase::ECString*>(obj->vf18() + 0x1cc);
        } else {
            if (obj->objectType == 4) {
                char* p = reinterpret_cast<char*>(obj->vf08()) + 0x18;
                result = CopyResRef(p + 0x68).GetBuffer();
            } else if (obj->objectType == 3) {
                char* p = reinterpret_cast<char*>(obj->vf1C()) + 0x18;
                result = CopyResRef(p + 0x68).GetBuffer();
            }
        }
    }
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return -638;
    return 0;
}
