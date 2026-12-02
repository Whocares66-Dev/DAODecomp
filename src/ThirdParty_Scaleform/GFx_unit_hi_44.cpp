// 0x009EB170 is GEdgeAA's implicit default constructor, emitted by the
// GFxEdgeAAGenerator constructor (0x009EB1E0), which is still a stand-in in
// GFx_block_009E8000.cpp; it moves with that constructor.
#include <intrin.h>
// Initializes the 33-word data block.
// From src/ThirdParty_Scaleform/0x009EB170_FUN_009EB170.cpp
// FUNCTION: 0x009EB170
unsigned int *__fastcall FUN_009EB170(unsigned int *self)
{
    unsigned int *p = self;
    unsigned int zero = (unsigned int)((char *)self - (char *)self);
    unsigned int forty = 0x40;
    p[0] = zero;
    p[1] = zero;
    p[2] = zero;
    p[3] = zero;
    _ReadWriteBarrier();
    p[4] = forty;
    p[5] = zero;
    p[6] = zero;
    p[7] = zero;
    p[8] = zero;
    p[9] = forty;
    p[10] = zero;
    p[11] = zero;
    p[12] = zero;
    p[13] = zero;
    p[14] = forty;
    p[15] = zero;
    p[16] = zero;
    p[17] = zero;
    p[18] = zero;
    p[19] = zero;
    p[20] = zero;
    p[21] = zero;
    p[22] = forty;
    p[23] = zero;
    p[24] = zero;
    p[25] = zero;
    p[26] = zero;
    p[27] = forty;
    p[28] = zero;
    p[29] = zero;
    p[30] = zero;
    p[31] = zero;
    p[32] = forty;
    return self;
}
