// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxStreamContext.h"
#include "gfx/GTypes.h"

static const UByte DAT_00B4C0C0[33] = {0, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2,
                                       3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4};

// Reads an unsigned integer of the given bit width from a bitstream context.
// FUNCTION: 0x00944A30
static UInt FUN_00944A30(GFxStreamContext *ctx, UInt bitcount)
{
    UInt curBit = ctx->CurBitIndex;
    UInt mask = (1 << (8 - curBit)) - 1;
    UInt bits = curBit + bitcount;
    UInt v;
    UInt shift;

    switch (DAT_00B4C0C0[bitcount])
    {
    case 0:
        return 0;
    case 1:
        if (bits <= 8)
        {
            v = ctx->pData[ctx->CurByteIndex] & mask;
            shift = 8 - bits;
        }
        else
        {
            v = ((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1];
            ctx->CurByteIndex += 1;
            shift = 16 - bits;
        }
        break;
    case 2:
        if (bits <= 16)
        {
            v = ((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1];
            ctx->CurByteIndex += 1;
            shift = 16 - bits;
        }
        else
        {
            v = ((((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1]) << 8) |
                ctx->pData[ctx->CurByteIndex + 2];
            ctx->CurByteIndex += 2;
            shift = 24 - bits;
        }
        break;
    case 3:
        if (bits <= 24)
        {
            v = ((((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1]) << 8) |
                ctx->pData[ctx->CurByteIndex + 2];
            ctx->CurByteIndex += 2;
            shift = 24 - bits;
        }
        else
        {
            v = ((((((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1]) << 8) |
                  ctx->pData[ctx->CurByteIndex + 2])
                 << 8) |
                ctx->pData[ctx->CurByteIndex + 3];
            ctx->CurByteIndex += 3;
            shift = 32 - bits;
        }
        break;
    case 4:
        if (bits <= 32)
        {
            v = ((((((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1]) << 8) |
                  ctx->pData[ctx->CurByteIndex + 2])
                 << 8) |
                ctx->pData[ctx->CurByteIndex + 3];
            ctx->CurByteIndex += 4;
            shift = 32 - bits;
        }
        else
        {
            v = ((((((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1]) << 8) |
                  ctx->pData[ctx->CurByteIndex + 2])
                 << 8) |
                ctx->pData[ctx->CurByteIndex + 3];
            ctx->CurByteIndex += 4;
            UInt rem = bits - 32;
            v = (v << rem) | (ctx->pData[ctx->CurByteIndex] >> (8 - rem));
            ctx->CurBitIndex = rem;
            return v;
        }
        break;
    default:
        v = 0;
        shift = 0;
        break;
    }

    if (shift != 0)
    {
        v >>= shift;
        ctx->CurBitIndex = 8 - shift;
    }
    else
    {
        ctx->CurByteIndex += 1;
        ctx->CurBitIndex = 0;
    }
    return v;
}

UInt Keep_Caller(GFxStreamContext *ctx, UInt n)
{
    return FUN_00944A30(ctx, n);
}
