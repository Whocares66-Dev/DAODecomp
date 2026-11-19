#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushObject(int value);
};

class CObjA;
class CObjB {
public:
    int pad0[0xc60 / 4];
};

class CObjA {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual CObjB* GetB();
    int pad0[0x250 / 4];
    int unk254;
};

class CClientExoApp {
public:
    CObjA* GetObjectById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETAREAORATTACKTARGET(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00655000
int ScriptCommand::GETAREAORATTACKTARGET(int param_1, int)
{
    unsigned int id = 0xffffffff;
    int value = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CObjA* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        if (param_1 == 0xdf)
            value = obj->unk254;
        CObjB* b = obj->GetB();
        if (b != 0 && param_1 == 0x20a && *(int*)((char*)b + 0xc60) != 0)
            value = *(int*)(*(int*)((char*)b + 0xc60) + 4);
    }
    return g_pVirtualMachine->StackPushObject(value) ? 0 : -638;
}
