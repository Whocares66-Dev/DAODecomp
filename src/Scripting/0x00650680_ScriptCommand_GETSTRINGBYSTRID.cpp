#include <windows.h>

#include <LocString.h>


class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushString(ECBase::ECString* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETSTRINGBYSTRID(int, int);
};

// FUNCTION: 0x00650680
int ScriptCommand::GETSTRINGBYSTRID(int, int)
{
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    LocString s(id);
    void* text = s.GetText();
    if (g_pVirtualMachine->StackPushString((ECBase::ECString*)text) == 0)
        return -638;
    return 0;
}
