#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>





class ScriptCommand {
public:
    int SENDGAMEEVENTTORUNDB(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0064E4E0
int ScriptCommand::SENDGAMEEVENTTORUNDB(int, int argc)
{
    ECBase::ECString w0;
    int v0, v1, v2, v3, v4;
    v3 = -1;
    v0 = -1;
    ECBase::ECString wA;
    ECBase::ECString wB;
    ECBase::ECString wC;
    ECBase::ECString wD;
    ECBase::ECString wE;
    ECBase::ECString wF;
    v1 = 0;
    v2 = 0;
    v4 = 0;
    if (!g_pVirtualMachine->StackPopInteger(&v1)) return -639;
    if (!g_pVirtualMachine->StackPopObject(&v3)) return -639;
    if (!g_pVirtualMachine->StackPopObject(&v0)) return -639;
    if (!g_pVirtualMachine->StackPopInteger(&v2)) return -639;
    if (!g_pVirtualMachine->StackPopInteger(&v4)) return -639;
    if (!g_pVirtualMachine->StackPopString(&wD)) return -639;
    if (!g_pVirtualMachine->StackPopString(&wE)) return -639;
    if (argc >= 8) {
        if (!g_pVirtualMachine->StackPopString(&wA)) return -639;
    } else {
        ECBase::ECString::Format(&wA, (unsigned short*)L"xE");
    }
    return 0;
}
