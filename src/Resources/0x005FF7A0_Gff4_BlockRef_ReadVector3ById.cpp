#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {




__forceinline unsigned int GetFieldOffset(const Field* field) { return field->unk08; }

class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
    void* ReadVector3Checked(void* out, unsigned int offset, TypeWord typeWord);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void* ReadVector3ById(void* out, unsigned int label, void* defaultValue);
};

}

// FUNCTION: 0x005FF7A0
void* Gff4::BlockRef::ReadVector3ById(void* out, unsigned int label, void* defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(label));
    if (field != 0) {
        block->ReadVector3Checked(out, unk4 + GetFieldOffset(field), reinterpret_cast<const TypeWord&>(field->typeWord));
        return out;
    }
    float* o = (float*)out;
    float* d = (float*)defaultValue;
    o[0] = d[0];
    o[1] = d[1];
    o[2] = d[2];
    return out;
}
