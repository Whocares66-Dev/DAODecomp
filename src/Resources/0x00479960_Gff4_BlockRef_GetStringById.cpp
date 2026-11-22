#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& o);
    ~wstring();
};
}

namespace Gff4 {

struct ScopedTypeWord : TypeWord {
    ScopedTypeWord(unsigned int x) : TypeWord(x) {}
    ~ScopedTypeWord() {}
};

__forceinline unsigned int GetOffset(const Field* field) { return field->unk08; }

class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
    void* ReadStringChecked(void* out, unsigned int offset, TypeWord typeWord);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void* GetStringById(void* out, unsigned int id, void* defaultValue);
};

}

// FUNCTION: 0x00479960
void* Gff4::BlockRef::GetStringById(void* out, unsigned int id, void* defaultValue)
{
    volatile int tmp = 0;
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(id));
    if (field != 0) {
        block->ReadStringChecked(out, unk4 + GetOffset(field), Gff4::ScopedTypeWord(field->typeWord));
        return out;
    }
    ((std::wstring*)out)->std::wstring::wstring(*(const std::wstring*)defaultValue);
    return out;
}
