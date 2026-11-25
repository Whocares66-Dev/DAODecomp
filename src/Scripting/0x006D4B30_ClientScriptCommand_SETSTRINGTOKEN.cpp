#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class TokenObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void SetValue(ECBase::ECString* value);
};

namespace SmartData {
class TokenManager {
public:
    static TokenManager* Get();
    TokenObject* Find(ECBase::ECString* key, int hint);
};
}

class ClientScriptCommand {
public:
    int SETSTRINGTOKEN(int commandId, int argumentCount);
};

// FUNCTION: 0x006D4B30
int ClientScriptCommand::SETSTRINGTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    ECBase::ECString value;
    int found = 0;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&value) == 0)
        return -0x27f;
    TokenObject* obj = SmartData::TokenManager::Get()->Find(&name, 0);
    if (obj != 0) {
        obj->SetValue(&value);
        found = 1;
    }
    if (g_VirtualMachine->StackPushInteger(found) == 0)
        return -0x27e;
    return 0;
}
