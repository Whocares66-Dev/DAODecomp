namespace Gff4 {

class Block;

struct TypeWord {
    unsigned int v;
    TypeWord() {}
    TypeWord(const TypeWord& o) : v(o.v) {}
};

class File {
public:
    unsigned int GetTypeSizeFwd(TypeWord typeWord);
};

class Block {
public:
    File* file;   // +0
    bool FindChild(unsigned int offset, Block** child);
    void WriteVector4At(unsigned int offset, float* q);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void SetListElementVector4(unsigned int index, const void* vec4);
};

}

// FUNCTION: 0x00A5A960
void Gff4::BlockRef::SetListElementVector4(unsigned int index, const void* vec4)
{
    Gff4::Block* child = 0;
    if (block->FindChild(unk4, &child)) {
        Gff4::TypeWord tw;
        tw.v = offset;
        unsigned int size = block->file->GetTypeSizeFwd(tw);
        child->WriteVector4At(size * index + 4, (float*)vec4);
    }
}
