#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

struct TypeWordArg : TypeWord {
    TypeWordArg(const unsigned int& word) : TypeWord(word) {}
    ~TypeWordArg() {}
};

class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
    void* ReadQuaternionChecked(void* out, unsigned int offset, TypeWordArg typeWord);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void* GetQuaternion(void* out, unsigned int fieldId, void* defaultValue);
};

}

__forceinline unsigned int GetOffset(const Gff4::Field* field)
{
    return field->unk08;
}

// FUNCTION: 0x00697C10
void* Gff4::BlockRef::GetQuaternion(void* out, unsigned int fieldId, void* defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = (Gff4::Field*)view.FindFieldById(fieldId);
    if (field != 0) {
        block->ReadQuaternionChecked(out, unk4 + GetOffset(field), field->typeWord);
        return out;
    }
    float* o = (float*)out;
    float* d = (float*)defaultValue;
    o[0] = d[0];
    o[1] = d[1];
    o[2] = d[2];
    o[3] = d[3];
    return out;
}
