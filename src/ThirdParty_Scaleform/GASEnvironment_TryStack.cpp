// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"

// FUNCTION: 0x00934B50 std::garray<GASUnknown_00934B50>::resize_impl
template void GTL::garray<GASUnknown_00934B50>::resize_impl(UPInt);

// FUNCTION: 0x00936110
void GASEnvironment::UnwindTryBlocks(UInt pc, int *ptryBlocksCount)
{
    int n = *ptryBlocksCount;
    if (n > 0)
    {
        for (; unkB4.size() > 0 && n >= 0; --n)
        {
            const GASUnknown_00934B50 &tb = unkB4[unkB4.size() - 1];
            if (pc >= (UInt)tb.StartPc &&
                pc < tb.StartPc + (UInt)(UInt16)(tb.pActionData[1] | (tb.pActionData[2] << 8)))
                return;
            --(*ptryBlocksCount);
            unkB4.resize(unkB4.size() - 1);
        }
    }
}

// FUNCTION: 0x00936190
GASUnknown_00934B50 GASEnvironment::PopTryBlock()
{
    const UPInt size = unkB4.size();
    GASUnknown_00934B50 block = unkB4[size - 1];
    unkB4.resize(size - 1);
    return block;
}
