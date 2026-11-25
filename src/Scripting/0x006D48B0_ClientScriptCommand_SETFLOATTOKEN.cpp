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
    virtual void SetFormatted(ECBase::ECString* s);
};
class TokenManager {
public:
    static TokenManager* Get();
    Token* Find(ECBase::ECString* name, void* zero);
};
}

class ClientScriptCommand {
public:
    int SETFLOATTOKEN(int commandId, int argumentCount);
};

// FUNCTION: 0x006D48B0
int ClientScriptCommand::SETFLOATTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    float value;
    int flag = 0;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopFloat(&value) == 0)
        return -0x27f;
    SmartData::Token* token = SmartData::TokenManager::Get()->Find(&name, 0);
    if (token != 0) {
        ECBase::ECString text;
        ECBase::ECString::Format(&text, (unsigned short*)L"%f", (double)value);
        token->SetFormatted(&text);
        flag = 1;
    }
    int pushed = g_VirtualMachine->StackPushInteger(flag);
    if (pushed == 0)
        return -0x27e;
    return 0;
}
