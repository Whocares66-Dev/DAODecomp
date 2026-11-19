#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPopInteger(void* out);
};

extern CVirtualMachine* g_VirtualMachine;

class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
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
    int SETANIMATION(int id, int nArgs);
};

// FUNCTION: 0x006D40A0
int ClientScriptCommand::SETANIMATION(int id, int nArgs)
{
    int objId = -1;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return -0x27f;
    unsigned short animArr[2];
    if (g_VirtualMachine->StackPopInteger(animArr) == 0)
        return -0x27f;
    void* obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0) {
        typedef void (__thiscall *AnimFn)(void*, int, float, float, int);
        void** vt = *(void***)obj;
        ((AnimFn)vt[0xb0 / 4])(obj, animArr[0], 1.0f, -2.0f, 1);
    }
    return 0;
}
