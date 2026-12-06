// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"

// FUNCTION: 0x0097B6A0 GBitsUtil::Cardinality<unsigned long>
template UInt8 GBitsUtil::Cardinality<UInt32>(UInt32);
