namespace Gff4 {

class Block {
public:
    bool FindChild(unsigned int offset, Block** child);
};

struct Handle {
    Block* block;
    unsigned int unk4;
    unsigned int typeWord;
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    int* GetTypeWord(int* out);
    Handle ResolveReference();
};

}

// FUNCTION: 0x00643220
Gff4::Handle Gff4::BlockRef::ResolveReference()
{
    Gff4::Block* child = 0;
    int typeTmp;
    Gff4::Handle r;
    if (block->FindChild(unk4, &child)) {
        unsigned int* tw = (unsigned int*)GetTypeWord(&typeTmp);
        unsigned char bit = (unsigned char)(*tw >> 30);
        if (bit & 1) {
            tw = (unsigned int*)GetTypeWord(&typeTmp);
            *tw = *tw & 0xbfffffff;
            unsigned int v = *tw;
            r.unk4 = 0;
            r.block = child;
            r.typeWord = v;
            return r;
        }
    }
    r.block = 0;
    r.typeWord = 0;
    r.unk4 = 0;
    return r;
}
