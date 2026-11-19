namespace Gff4 {

class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class File {
public:
    TemplateView* GetTemplateViewRef(void* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    bool HasField(unsigned int id);
};

}

// FUNCTION: 0x004D9F90
bool Gff4::BlockRef::HasField(unsigned int id)
{
    unsigned int buf[4];
    Gff4::File* f = block->file;
    return f->GetTemplateViewRef(buf, offset)->FindFieldById(id) != 0;
}
