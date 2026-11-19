namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& o);
    ~wstring();
};
}

namespace Gff4 {

struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) { v = x; }
    TypeWord(const TypeWord& o) { v = o.v; }
    ~TypeWord() {}
};

struct Field {
    unsigned int unk0;
    TypeWord typeWord;   // +4
    unsigned int offset; // +8
    __forceinline unsigned int GetOffset() const { return offset; }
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
    Gff4::Field* field = view.FindFieldById(id);
    if (field != 0) {
        block->ReadStringChecked(out, unk4 + field->GetOffset(), field->typeWord);
        return out;
    }
    ((std::wstring*)out)->std::wstring::wstring(*(const std::wstring*)defaultValue);
    return out;
}
