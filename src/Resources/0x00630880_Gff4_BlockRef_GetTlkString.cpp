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
    void* ReadTlkStringAt(void* out, unsigned int offset, TypeWord typeWord);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void* GetTlkString(void* out, unsigned int id, void* defaultValue);
};

struct TlkString {
    unsigned char flag0;
    unsigned int v4;
    std::wstring text8;
    unsigned char b24;
    unsigned char b25;
    unsigned char b26;
};

}

// FUNCTION: 0x00630880
void* Gff4::BlockRef::GetTlkString(void* out, unsigned int id, void* defaultValue)
{
    volatile int tmp = 0;
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = view.FindFieldById(id);
    if (field != 0) {
        block->ReadTlkStringAt(out, unk4 + field->GetOffset(), field->typeWord);
        return out;
    }
    Gff4::TlkString* o = (Gff4::TlkString*)out;
    Gff4::TlkString* d = (Gff4::TlkString*)defaultValue;
    o->flag0 = d->flag0;
    o->v4 = d->v4;
    ((std::wstring*)&o->text8)->std::wstring::wstring(d->text8);
    o->b24 = d->b24;
    o->b25 = d->b25;
    o->b26 = d->b26;
    return out;
}
