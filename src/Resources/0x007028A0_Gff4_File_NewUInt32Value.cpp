// Candidate for 0x007028A0 Gff4::File::NewUInt32Value.

namespace Gff4 {
struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) : v(x) {}
    TypeWord(const TypeWord& o) : v(o.v) {}
};
class Block {
public:
    void WriteUint32(unsigned int offset, const unsigned int* value);
};
class File {
public:
    Block* NewBlockFwd(TypeWord typeWord, unsigned int count, void* data);
    void* NewUInt32Value(const unsigned int* value);
};
}

// FUNCTION: 0x007028A0
void* Gff4::File::NewUInt32Value(const unsigned int* value) {
    Block* block = NewBlockFwd(TypeWord(4), 0, 0);
    block->WriteUint32(0, value);
    return block;
}
