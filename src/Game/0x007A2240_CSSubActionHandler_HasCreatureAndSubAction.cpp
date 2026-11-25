#include "CSSubActionHandler.h"


// FUNCTION: 0x007A2240
bool __stdcall CSSubActionHandler::HasCreatureAndSubAction(void *creature, void *subAction)
{
    if (creature == 0)
        return false;
    return subAction != 0 ? true : false;
}
