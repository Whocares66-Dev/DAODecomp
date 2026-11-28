#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

struct GFxConstShapeNoStyles
{
    char pad0[0x2c];
    unsigned char flags;
    char pad2D[3];
    unsigned char *data;
};

struct ScaleformObject
{
    GFxConstShapeNoStyles *source;
    unsigned char *data;
    int unk08;
    int pos;
    unsigned bit;
    int unk14, unk18, unk1C;
    unsigned char state;
    char pad21[3];
    int unk24, unk28, x, y, unk34, unk38;
    unsigned unk3C, unk40, unk44, unk48;
    int unk4C, unk50;
    char pad54[0x18];
    float scale;
    unsigned char flags;

    void FUN_00946A30();
    ScaleformObject *FUN_00947220(GFxConstShapeNoStyles *shape);

    __forceinline unsigned Read4(unsigned startBit)
    {
        unsigned value;
        switch (startBit)
        {
        case 0:
            value = data[(volatile int &)pos] >> 4;
            bit = 4;
            break;
        case 1:
            value = (data[(volatile int &)pos] >> 3) & 15;
            bit = 5;
            break;
        case 2:
            value = (data[(volatile int &)pos] >> 2) & 15;
            bit = 6;
            break;
        case 3:
            value = (data[(volatile int &)pos] >> 1) & 15;
            bit = 7;
            break;
        case 4:
            value = data[pos] & 15;
            bit = 0;
            ++pos;
            break;
        case 5:
            value = ((data[pos] & 7) << 1) | (data[pos + 1] >> 7);
            bit = 1;
            ++pos;
            break;
        case 6:
            value = ((data[pos] & 3) << 2) | (data[pos + 1] >> 6);
            bit = 2;
            ++pos;
            break;
        case 7:
            value = ((data[pos] & 1) << 3) | (data[pos + 1] >> 5);
            bit = 3;
            ++pos;
            break;
        default:
            value = 0;
        }
        return value;
    }
};

// Initializes a shape path reader and advances to the first record.
// FUNCTION: 0x00947220
ScaleformObject *ScaleformObject::FUN_00947220(GFxConstShapeNoStyles *shape)
{
    source = shape;
    data = shape->data;
    unk08 = -1;
    pos = 0;
    bit = 0;
    _ReadWriteBarrier();
    state = 0;
    if (data)
    {
        _ReadWriteBarrier();
        unsigned char header = data[pos];
        ++pos;
        _ReadWriteBarrier();
        flags = header;
        if (shape->flags & 2)
        {
            flags |= 0x80;
            scale = 0.05f;
        }
        else
        {
            scale = 1.0f;
        }
        pos += ((flags >> 3) & 3) + 1;
        _ReadWriteBarrier();
        if (flags & 1)
        {
            int offset = static_cast<volatile int &>(pos);
            unsigned short value = (data[offset + 1] << 8) | data[offset];
            pos = offset + 2;
            unk3C = value;
        }
        else
        {
            unk3C = 0;
        }
        _ReadWriteBarrier();
        unsigned startBit;
        if (flags & 2)
        {
            unsigned short value = (data[pos + 1] << 8) | data[pos];
            pos += 2;
            unk40 = value;
            unk34 = 0;
            unk38 = 0;
            _ReadWriteBarrier();
            startBit = bit;
        }
        else
        {
            unk40 = 0;
            unk34 = 0;
            unk38 = 0;
            _ReadWriteBarrier();
            startBit = bit;
        }
        unk44 = Read4(startBit);
        unk48 = Read4(bit);
        y = 0;
        x = 0;
        unk4C = 0;
        unk50 = 0;
        unk1C = 0;
        unk18 = 0;
        unk14 = 0;
        FUN_00946A30();
    }
    else
    {
        flags = 0;
        unk40 = 0;
        scale = 1.0f;
        unk3C = 0;
        unk38 = 0;
        unk34 = 0;
        unk48 = 0;
        unk44 = 0;
        y = 0;
        x = 0;
        unk4C = 0;
        unk50 = 0;
        unk1C = 0;
        unk18 = 0;
        unk14 = 0;
        unk28 = 0;
        unk24 = 0;
        state = 1;
    }
    return this;
}
