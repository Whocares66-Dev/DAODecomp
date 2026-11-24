#include "Gff4/BlockRef.h"
namespace Gff4 {

class Block {
public:
    bool FindChild(unsigned int offset, Block** child);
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
