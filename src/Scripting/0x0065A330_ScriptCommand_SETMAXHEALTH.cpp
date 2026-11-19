#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(void* value);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETMAXHEALTH(int, int);
    int SETCONTROLLABLE(int, int);
    int SETROAMRADIUS(int, int);
    int GETITEMMATERIALPROGRESSION(int, int);
    int GETPREVIOUSCOMMAND(int, int);
    int GETBASEITEMTYPE(int, int);
    int GETCURRENTCOMMAND(int, int);
    int CLEARAMBIENTDIALOGS(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065A330
int ScriptCommand::SETMAXHEALTH(int, int)
{
    struct { int obj; short value; } s;
    if (g_pVirtualMachine->StackPopObject(&s.obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&s.value) == 0)
        return -639;
    void* target = (void*)g_clientExoApp->GetObjectById(s.obj);
    if (target != 0) {
        void** vtbl = *(void***)target;
        typedef void (__thiscall *Fn)(void*, int);
        ((Fn)vtbl[75])(target, (int)s.value);
    }
    return 0;
}
