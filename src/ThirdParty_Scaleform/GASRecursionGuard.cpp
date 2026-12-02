// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxArray.h"

// FUNCTION: 0x009B5D80
GASRecursionGuard::~GASRecursionGuard()
{
    ThisPtr->CallEpilog();
}

// FUNCTION: 0x009B5D70
GASRecursionGuard::GASRecursionGuard(const GASArrayObject *pThis) : ThisPtr(pThis)
{
    ThisPtr->CallProlog();
}
