#include "CClientExoApp.h"
#include "CCModule.h"
#include "ECBase/ECString.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x0065F8F0
int ScriptCommand::SETSHAREDCHARAREANAME(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return -639;
    if (g_clientExoApp->GetModule() != 0) {
        g_clientExoApp->GetModule()->SetSharedCharAreaName(a);
        g_clientExoApp->GetModule()->SetSharedChar2DAName(b);
    }
    return 0;
}
