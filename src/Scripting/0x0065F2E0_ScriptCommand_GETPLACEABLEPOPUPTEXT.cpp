#include "CClientExoApp.h"
#include "CCPlaceable.h"
#include "LocString.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x0065F2E0
int ScriptCommand::GETPLACEABLEPOPUPTEXT(int, int)
{
    ECBase::ECString text;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlaceable* placeable = g_clientExoApp->GetPlaceableById(obj);
    if (placeable != 0)
        text = *(const ECBase::ECString*)placeable->locPopupText.GetText();
    if (g_pVirtualMachine->StackPushString(&text) == 0)
        return -638;
    return 0;
}
