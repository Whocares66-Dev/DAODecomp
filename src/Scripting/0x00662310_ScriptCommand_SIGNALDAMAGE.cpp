#include "CClientExoApp.h"
#include "CCCreature.h"
#include "FloatyLayer.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

unsigned char __cdecl IsObjectOnScreen(void* object, void* offset, int marginX, int marginY);  // 0x007C4D20

// FUNCTION: 0x00662310
int ScriptCommand::SIGNALDAMAGE(int, int)
{
    int a = -1;
    int b = -1;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    CCCreature* object = g_clientExoApp->GetCreatureById(a);
    CCCreature* object_00 = g_clientExoApp->GetCreatureById(b);
    if (object != 0 && object_00 != 0) {
        if (object_00->isInParty.Get()) {
            if (object->isHostile.Get()) {
                if (IsObjectOnScreen(object_00, 0, 0, 0)) {
                    if (!IsObjectOnScreen(object, 0, 0, 0)) {
                        FloatyLayer::Get()->SignalDamage(object);
                    }
                }
            }
        }
    }
    return 0;
}
