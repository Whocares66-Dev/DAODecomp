namespace Gff4 {

class Block {
public:
    char pad0[0x18];
    int unk18;
};

class GenericRef {
public:
    Block *block;
    unsigned int offset;
    int unk8;
    unsigned int unkC;
    unsigned int *GetStructReader(unsigned int *out);
};

}

// FUNCTION: 0x004D53E0
unsigned int *Gff4::GenericRef::GetStructReader(unsigned int *out)
{
    int size = unk8;
    if (size != -1) {
        Block *b = block;
        unsigned int lo = offset;
        out[2] = unkC;
        unsigned int end = (unsigned int)(b->unk18 + size);
        out[1] = lo;
        end += (unsigned int)b;
        out[0] = (unsigned int)b;
        out[3] = end;
        lo += (unsigned int)b;
        if ((end > lo) || (end <= (unsigned int)b)) {
            volatile unsigned int *v = out;
            v[3] = 0;
            v[1] = 0;
            v[0] = 0;
        }
    } else {
        volatile unsigned int *v = out;
        v[2] = 0;
        v[3] = 0;
        v[1] = 0;
        v[0] = 0;
    }
    return out;
}
