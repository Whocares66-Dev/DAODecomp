#include "ECBase/ECString.h"
#include <windows.h>

class CVirtualMachine {
public:
    int StackPopString(ECBase::ECString* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;


namespace SmartData {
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
    virtual void vslot28();
    virtual void vslot2C();
    virtual ECBase::ECString GetString();
};

class TokenManager {
public:
    void* Find(ECBase::ECString* name, int extra);
    static TokenManager* Get();
};
}

class ClientScriptCommand {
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
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void unk3C(int value);
    int GETINTTOKEN(int commandId, int argumentCount);
private:
    int unk04[4];
    int unk14;
};

__forceinline ECBase::ECString* AsString(const ECBase::ECString& s)
{
    return (ECBase::ECString*)&s;
}

// FUNCTION: 0x006D4560
int ClientScriptCommand::GETINTTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    int result = -1;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return -0x27f;
    SmartData::TokenObject* found = (SmartData::TokenObject*)SmartData::TokenManager::Get()->Find(&name, 0);
    if (found != 0) {
        result = AsString(found->GetString())->WideToLongSigned();
    }
    if (g_VirtualMachine->StackPushInteger(result) == 0)
        return -0x27e;
    return 0;
}
