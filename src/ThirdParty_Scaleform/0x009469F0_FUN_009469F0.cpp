// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShape.h"
#include "gfx/GFxConstShapeNoStyles.h"

static UInt32 GFx_ComputeBernsteinHash(const void* bufArg, UInt sizeArg, UInt32 seedArg = 5381)
{
    const UByte* dataVar = (const UByte*)bufArg;
    UInt32 hashVar = seedArg;
    while (sizeArg)
    {
        sizeArg--;
        hashVar = ((hashVar << 5) + hashVar) ^ (UInt)dataVar[sizeArg];
    }
    return hashVar;
}

// FUNCTION: 0x009469F0
UInt32 GFxConstShapeNoStyles::vf07() const
{
    const UByte* paths = pPaths;
    UInt memszVar = GFxSwfPathData::GetMemorySize(paths);
    return GFx_ComputeBernsteinHash(paths, memszVar, 0);
}
