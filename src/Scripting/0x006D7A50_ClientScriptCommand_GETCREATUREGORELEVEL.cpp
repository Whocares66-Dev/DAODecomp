#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_VirtualMachine;

class ScriptBackend {
public:
    float ForScript_GetCreatureGoreLevel();
};

class Creature {
public:
    int pad0[0x7b0 / 4];
    ScriptBackend* scriptBackend;
};

class CClientExoApp {
public:
    Creature* GetCreatureById(unsigned int id);
};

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
    int GETCREATUREGORELEVEL(int commandId, int argumentCount);
};

// FUNCTION: 0x006D7A50
int ClientScriptCommand::GETCREATUREGORELEVEL(int commandId, int argumentCount)
{
    unsigned int objId;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return -0x27f;
    float level = 0.0f;
    Creature* c = g_clientExoApp->GetCreatureById(objId);
    if (c != 0 && c->scriptBackend != 0)
        level = c->scriptBackend->ForScript_GetCreatureGoreLevel();
    return g_VirtualMachine->StackPushFloat(level) != 0 ? 0 : -0x27e;
}
