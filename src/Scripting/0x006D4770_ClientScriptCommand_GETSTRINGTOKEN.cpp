#include <windows.h>
#include "ECBase/ECString.h"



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
    virtual void vslot28();
    virtual void vslot2C();
    virtual ECBase::ECString GetText();
};

class TokenManager {
public:
    static TokenManager* Get();
    Token* Find(const ECBase::ECString* key, void* extra);
};
}

class CVirtualMachine {
public:
    int StackPopString(ECBase::ECString* s);
    int StackPushString(ECBase::ECString* s);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int GETSTRINGTOKEN(int commandId, int argumentCount);
};

// FUNCTION: 0x006D4770
int ClientScriptCommand::GETSTRINGTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString popped;
    ECBase::ECString result;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return -0x27f;
    SmartData::Token* tok = SmartData::TokenManager::Get()->Find(&popped, 0);
    if (tok != 0)
        result = tok->GetText();
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return -0x27e;
    return 0;
}
