// Candidate for 0x0053DAB0 GraphicsStructures::EmitterFlipbook::EmitterFlipbook.

namespace GraphicsStructures {
class EmitterFlipbook {
public:
    EmitterFlipbook();
    unsigned char flag0;
    unsigned char flag1;
    unsigned char flag2;
    unsigned char flag3;
    float unk4;
    unsigned char flag8;
};
}

// FUNCTION: 0x0053DAB0
GraphicsStructures::EmitterFlipbook::EmitterFlipbook()
{
    unk4 = 0.0f;
    flag0 = 0;
    flag1 = 1;
    flag2 = 1;
    flag3 = 0;
    flag8 = 0;
}
