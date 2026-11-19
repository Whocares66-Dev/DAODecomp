#include <windows.h>

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CClientItem;

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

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
    int GETITEMVALUE(int commandId, int argumentCount);
};

// FUNCTION: 0x006D9890
int ClientScriptCommand::GETITEMVALUE(int commandId, int argumentCount)
{
    int value = 0;
    void* obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    void* item = g_clientExoApp->GetItemById((unsigned int)obj);
    if (item != 0)
        value = ((SmartData::Attribute*)((char*)item + 0x5a8))->Get();
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : -0x27e;
}
