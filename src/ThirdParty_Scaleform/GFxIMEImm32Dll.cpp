// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxIMEImm32Dll.h"
#include "gfx/GMemory.h"

#pragma inline_depth(0)
GFxIMEImm32Dll *EmitGFxIMEImm32DllConstructor(void *storage)
{
    return new (storage) GFxIMEImm32Dll;
}
#pragma inline_depth()

// FUNCTION: 0x0094D2C0 GFxIMEImm32Dll::GFxIMEImm32Dll
