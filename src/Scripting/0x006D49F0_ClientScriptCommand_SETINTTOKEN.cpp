#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



namespace SmartData {
class Token {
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
    virtual void vslot28(ECBase::ECString* s);
};

class TokenManager {
public:
    static TokenManager* Get();
    Token* Find(ECBase::ECString* name, int flag);
};
}



class ClientScriptCommand {
public:
    int SETINTTOKEN(int commandId, int argumentCount);
};

// FUNCTION: 0x006D49F0
int ClientScriptCommand::SETINTTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    int ok = 0;
    int value;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&value) == 0)
        return -0x27f;
    SmartData::Token* token = SmartData::TokenManager::Get()->Find(&name, 0);
    if (token != 0) {
        ECBase::ECString text;
        ECBase::ECString::Format(&text, (unsigned short*)L"%d", value);
        token->vslot28(&text);
        ok = 1;
    }
    if (g_VirtualMachine->StackPushInteger(ok) == 0)
        return -0x27e;
    return 0;
}
