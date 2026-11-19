namespace Gff4 {

class Block {
public:
    bool FindChild(unsigned int offset, Block** child);
};

struct Handle {
    Block* block;
    unsigned int unk4;
    unsigned int value;
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    unsigned int* ReadDword(unsigned int* out);
    Handle ResolveStruct();
};

}

// FUNCTION: 0x00642D10
Gff4::Handle Gff4::BlockRef::ResolveStruct()
{
    unsigned int tmp;
    Gff4::Block* child = 0;
    Gff4::Handle r;
    if (block->FindChild(unk4 + 4, &child)) {
        unsigned int* p = ReadDword(&tmp);
        unsigned char w = (unsigned char)(*p >> 30);
        if (w & 1) {
            unsigned int* q = ReadDword(&tmp);
            *q &= 0xbfffffff;
            r.unk4 = 0;
            r.block = child;
            r.value = *q;
            return r;
        }
    }
    r.block = 0;
    r.value = 0;
    r.unk4 = 0;
    return r;
}
