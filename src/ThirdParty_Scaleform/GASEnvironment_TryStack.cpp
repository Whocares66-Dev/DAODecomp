// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"

// FUNCTION: 0x00934B50 std::garray<GASUnknown_00934B50>::resize_impl
template void GTL::garray<GASUnknown_00934B50>::resize_impl(UPInt);

// FUNCTION: 0x00936190
GASUnknown_00934B50 GASEnvironment::PopTryBlock()
{
    const UPInt size = unkB4.size();
    GASUnknown_00934B50 block = unkB4[size - 1];
    unkB4.resize(size - 1);
    return block;
}
