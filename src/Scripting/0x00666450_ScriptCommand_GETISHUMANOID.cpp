#include <windows.h>

class ScriptBackend {
public:
    bool ForScript_IsHumanoid();
};

class ExoObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual ScriptBackend* vf10();
};

class CClientExoApp {
public:
    ExoObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETISHUMANOID(int, int);
};

// FUNCTION: 0x00666450
int ScriptCommand::GETISHUMANOID(int, int)
{
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    bool bl = false;
    ExoObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj) {
        if (obj->vf10()) {
            ScriptBackend* sb = obj->vf10();
            if (sb->ForScript_IsHumanoid())
                bl = true;
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(bl);
    return (r != 0) ? 0 : -638;
}
