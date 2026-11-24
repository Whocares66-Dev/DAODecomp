#include <windows.h>
#include "ECBase/ECString.h"



class CVirtualMachine {
public:
    int StackPopString(ECBase::ECString* s);
    int StackPopInteger(int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int FINDSUBSTRING(int id, int nArgs);
};

// FUNCTION: 0x006D3270
int ClientScriptCommand::FINDSUBSTRING(int id, int nArgs)
{
    ECBase::ECString haystack;
    ECBase::ECString needle;
    int pos;
    if (g_VirtualMachine->StackPopString(&haystack) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&needle) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&pos) == 0)
        return -0x27f;
    int found = haystack.find(needle, pos);
    if (g_VirtualMachine->StackPushInteger(found) == 0)
        return -0x27e;
    return 0;
}
