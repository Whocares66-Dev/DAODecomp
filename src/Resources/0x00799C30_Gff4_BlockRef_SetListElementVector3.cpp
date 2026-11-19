namespace Gff4 {

class TypeWord {
public:
    unsigned int value;
    TypeWord(unsigned int v) : value(v) {}
    TypeWord(const TypeWord& o) : value(o.value) {}
};

class File {
public:
    unsigned int GetTypeSizeFwd(TypeWord typeWord);
};

class Block {
public:
    File* file;   // +0
    bool FindChild(unsigned int offset, void** child);
    void WriteVector4AlignedAt(unsigned int offset, const float* source);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void SetListElementVector3(unsigned int index, const float* vec3);
};

}

// FUNCTION: 0x00799C30
void Gff4::BlockRef::SetListElementVector3(unsigned int index, const float* vec3)
{
    void* child = 0;
    if (block->FindChild(unk4, &child)) {
        unsigned int sz = block->file->GetTypeSizeFwd(TypeWord(offset));
        ((Block*)child)->WriteVector4AlignedAt(sz * index + 4, vec3);
    }
}
