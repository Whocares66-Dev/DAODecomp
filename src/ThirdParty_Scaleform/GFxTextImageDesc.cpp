#define GFXTEXTIMAGEDESC_OUT_OF_LINE
#include "GFxTextImageDesc.h"
#include <new>

// From src/ThirdParty_Scaleform/0x00920540_FUN_00920540.cpp
// FUNCTION: 0x00920540
inline __declspec(noinline) GFxTextImageDesc::GFxTextImageDesc() throw()
    : BaseLineX(0), BaseLineY(0), ScreenWidth(0), ScreenHeight(0)
{
}

GFxTextImageDesc *EmitGFxTextImageDescCtor(void *mem)
{
    return ::new (mem) GFxTextImageDesc();
}
