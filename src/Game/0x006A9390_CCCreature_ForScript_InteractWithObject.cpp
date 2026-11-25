#include "CCObject.h"
#include "CCCreature.h"


// FUNCTION: 0x006A9390
void CCCreature::ForScript_InteractWithObject(int a1, bool a2, int a3, int a4, int a5, bool a6, bool a7)
{
    field_C74 = a3;
    field_C78 = a4;
    field_C7C = a5;
    field_C80 = a6;
    if (GetCurrentCommandType() != 0x25)
    {
        QueueInteractCommand(a1, a2, a7);
    }
}
