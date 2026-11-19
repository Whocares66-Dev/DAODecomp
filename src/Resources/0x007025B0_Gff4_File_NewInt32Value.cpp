namespace Gff4 {
struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) : v(x) {}
    TypeWord(const TypeWord& o) : v(o.v) {}
};
class Block {
public:
    void WriteUint32(unsigned int offset, unsigned int* value);
};
class File {
public:
    Block* NewBlockFwd(TypeWord typeWord, unsigned int count, void* data);
    void* NewInt32Value(const int* value);
};
}

// FUNCTION: 0x007025B0
void* Gff4::File::NewInt32Value(const int* value) {
    Block* block = NewBlockFwd(TypeWord(5), 0, 0);
    block->WriteUint32(0, (unsigned int*)value);
    return block;
}
