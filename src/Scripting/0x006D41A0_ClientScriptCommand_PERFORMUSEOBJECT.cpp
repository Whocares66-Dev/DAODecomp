#include <windows.h>

class Orders {
public:
    void UseObject(int a, int b, void* obj);
};

class GameModeController {
public:
    char pad0[0xac];
    Orders* orders;
};

class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
    char pad0[0x114];
    GameModeController* gameModeController;
};

class CVirtualMachine {
public:
    int StackPopObject(void* out);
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
    int PERFORMUSEOBJECT(int id, int nArgs);
};

// FUNCTION: 0x006D41A0
int ClientScriptCommand::PERFORMUSEOBJECT(int id, int nArgs)
{
    int a;
    int b;
    if (g_VirtualMachine->StackPopObject(&a) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopObject(&b) == 0)
        return -0x27f;
    if (g_clientExoApp->gameModeController != 0) {
        void* obj = g_clientExoApp->GetObjectById((unsigned int)b);
        if (obj != 0) {
            Orders* o = g_clientExoApp->gameModeController->orders;
            typedef void* (__thiscall *Fn)(void*, int);
            void* vt = *(void**)obj;
            void* r = ((Fn)((void**)vt)[64])(obj, 0);
            o->UseObject(a, b, r);
        }
    }
    return 0;
}
