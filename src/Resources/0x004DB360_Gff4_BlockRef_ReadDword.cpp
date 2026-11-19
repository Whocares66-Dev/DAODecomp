namespace Gff4 {

struct Size4 {
    int v;
    Size4(int x) : v(x) {}
    Size4(const Size4& o) : v(o.v) {}
};

class Block {
public:
    unsigned int ReadUint32Checked(unsigned int offset, Size4 unused);
};

class BlockRef {
public:
    Block* block;               // +0
    unsigned int offset;        // +4
    unsigned int* ReadDword(unsigned int* out);
};

}

// FUNCTION: 0x004DB360
unsigned int* Gff4::BlockRef::ReadDword(unsigned int* out)
{
    unsigned int v = block->ReadUint32Checked(offset, Size4(4));
    *out = v;
    return out;
}
