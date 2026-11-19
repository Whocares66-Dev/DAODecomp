#include <string.h>

namespace Gff4 {

struct Field {
    unsigned int unk0;
    unsigned int typeWord;   // +4
    unsigned int offset;     // +8
};

struct TemplateView {
    int pad0[4];
    Field* FindFieldById(unsigned int fieldId);
};

class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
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
    void* GetStructFieldRef(void* outBlockRef, unsigned int fieldId);
};

}

// FUNCTION: 0x00A5A8E0
void* Gff4::BlockRef::GetStructFieldRef(void* outBlockRef, unsigned int fieldId)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = view.FindFieldById(fieldId);
    if (field) {
        unsigned char neg = (unsigned char)((field->typeWord >> 31) & 1);
        if (neg) {
            unsigned int tw = field->typeWord & 0x7fffffff;
            unsigned int pos = field->offset + unk4;
            Gff4::BlockRef* r = (Gff4::BlockRef*)outBlockRef;
            r->block = block;
            r->unk4 = pos;
            r->offset = tw;
            return outBlockRef;
        }
    }
    Gff4::BlockRef* z = (Gff4::BlockRef*)outBlockRef;
    z->block = 0;
    z->unk4 = 0;
    z->offset = 0;
    return outBlockRef;
}
