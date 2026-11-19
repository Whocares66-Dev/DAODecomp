#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class Core {
public:
    template<class T> bool VectorContains(T* value);
};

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
    int INTRIGGER(int commandId, int argumentCount);
};

// FUNCTION: 0x006DA0D0
int ClientScriptCommand::INTRIGGER(int commandId, int argumentCount)
{
    unsigned int creatureId;
    unsigned int value;
    if (g_VirtualMachine->StackPopObject(&creatureId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopObject(&value) == 0)
        return -0x27f;
    int flag = 0;
    Core* list = 0;
    int creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0) {
        list = (Core*)(creature + 0xba8);
        if (list != 0)
            flag = list->VectorContains(&value);
    }
    int r = g_VirtualMachine->StackPushInteger(flag);
    return r != 0 ? 0 : -0x27e;
}
