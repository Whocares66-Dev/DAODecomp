#include "CCObject.h"


// FUNCTION: 0x007A1CC0
int __stdcall CCObject::AddWaitSubAction(void* owner, int delayMs, int front)
{
    if (owner != 0) {
        CDataArrays* arr = new CDataArrays();
        arr->SetInteger(0, delayMs);
        ((CCObject*)owner)->AddSubAction(0x24, (int)arr, front, 0, 0);
        return 1;
    }
    return 0;
}
