struct Newline { unsigned short value; __forceinline Newline(unsigned char c): value(c) {} };
struct Ref { int pad0[5]; void* unk14; char pad18[0x12]; unsigned short flags; };
struct GFxTextParagraphFormat;
int __fastcall FUN_0090EEA0(void* const*);
struct FormatTable;
struct Owner_009898A0;
struct Buffer {
    unsigned short* text; unsigned size; int unk8; char* unkc; char pad10[12]; unsigned position;
    int FUN_00985120();
    void FUN_0098BC90(FormatTable*, GFxTextParagraphFormat*);
    void FUN_0098B5C0(unsigned, const unsigned short*, unsigned, unsigned, Ref*);
    void FUN_0098BD90(unsigned, Buffer*, int, int, unsigned);
    void FUN_0098AFC0(unsigned);
    void FUN_00985E10(char*);
};
struct Paragraphs { Buffer** data; int size; };
struct Iterator { Paragraphs* paragraphs; int index; __forceinline bool IsFinished() const { return index < 0 || index >= paragraphs->size; } __forceinline unsigned GetPosition() const { if (paragraphs && index >= 0 && index < paragraphs->size) return paragraphs->data[index]->position; return 0; } __forceinline void Set(Paragraphs* p, int i) { paragraphs=p; index=i; } };
int FUN_00985090(const unsigned short*);
void __fastcall FUN_00985E10(char*, int, char*);
class FUN_00987A90Owner {
public:
    virtual void vf0(); virtual void vf4(); virtual void vf8(unsigned, unsigned, const unsigned short*);
    char pad4[12]; FormatTable* table; Paragraphs paragraphs; char pad1c[12]; unsigned char flags;
    unsigned FUN_009884B0();
    Iterator* FUN_00987A90(Iterator*, unsigned, unsigned*);
    Buffer* FUN_0098C3D0(GFxTextParagraphFormat*);
    Buffer* FUN_0098C550(Iterator*, GFxTextParagraphFormat*);
    void FUN_0098CB70();
    int FUN_0098CD20(const unsigned short*, unsigned, unsigned, int, Ref*, GFxTextParagraphFormat*);
};
extern char DAT_00C3FB73;
int FUN_00986000(Paragraphs*, unsigned*, char*);
__declspec(noinline) Iterator* FUN_00987A90Owner::FUN_00987A90(Iterator* out, unsigned key, unsigned* offset) {
    Paragraphs* array = &paragraphs;
    int idx = FUN_00986000(array, &key, &DAT_00C3FB73);
    if (idx != -1) {
        if (offset) *offset = key - array->data[idx]->position;
        out->paragraphs = array; out->index = idx;
    } else { out->paragraphs = 0; out->index = -1; }
    return out;
}
namespace GMemory { void __stdcall Free(void*); }
struct Callback;
struct CallbackVtable { void* unk0; void (__fastcall *unk4)(Callback*, int); };
struct Callback { int unk0[2]; CallbackVtable* unk8; };
struct Array { void* unk0; void FUN_00986B80(int); };
struct GFxTextAllocator { Buffer* FUN_0098B530(); };
GFxTextAllocator* __fastcall FUN_00989E90(void*);
void __fastcall FUN_0098C2F0(Paragraphs*, int, unsigned, Buffer**);
__declspec(noinline) Buffer* FUN_00987A90Owner::FUN_0098C550(Iterator* at, GFxTextParagraphFormat* format) {
    if (!at->paragraphs || at->index < 0 || at->index >= at->paragraphs->size)
        return FUN_0098C3D0(format);
    unsigned index = at->index;
    unsigned position = 0;
    if (index > 0) {
        Buffer* last = paragraphs.data[index-1];
        position = last->FUN_00985120() + last->position;
    }
    Buffer* item = FUN_00989E90(this)->FUN_0098B530();
    FUN_0098C2F0(&paragraphs, 0, index, &item);
    if (item) {
        Array* ranges = (Array*)((char*)item+0x10);
        ranges->FUN_00986B80(0);
        if (ranges->unk0) GMemory::Free(ranges->unk0);
        Callback* cb = (Callback*)item->unkc;
        if (cb) cb->unk8->unk4(cb, 0);
        GMemory::Free(item);
    }
    Buffer* result = paragraphs.data[index];
    if (!format) format = *(GFxTextParagraphFormat**)((char*)this+0x20);
    result->FUN_0098BC90(table, format);
    result->position = position;
    return result;
}
// Inserts text and updates paragraph positions.
// FUNCTION: 0x0098CD20
int FUN_00987A90Owner::FUN_0098CD20(const unsigned short* text, unsigned pos, unsigned count, int mode, Ref* ref, GFxTextParagraphFormat* format) {
    unsigned length = count;
    if (!length) return 0;
    if (pos > FUN_009884B0()) pos = FUN_009884B0();
    if (length == ~0u) length = FUN_00985090(text);
    vf8(pos, length, text);
    struct { union { unsigned startOffset; Iterator next; }; Iterator it; } traversal;
    unsigned& startOffset = traversal.startOffset;
    Iterator& next = traversal.next;
    Iterator& it = traversal.it;
    startOffset = 0;
    count = length;
    FUN_00987A90(&it, pos, &startOffset);
    int& index = it.index;
    int position = it.GetPosition();
    unsigned& ch = pos; ch = 0;
    unsigned total = 0;
    unsigned offset = startOffset;
    do {
        if (!it.paragraphs || index < 0 || index >= it.paragraphs->size) {
            FUN_0098C3D0(format);
            it.Set(&paragraphs, 0); index = it.index; offset = 0;
        }
        Buffer* p = it.paragraphs->data[index];
        if (!p->FUN_00985120()) p->FUN_0098BC90(table, format);
        unsigned n = 0, split = ~0u;
        if (mode == 0 && (unsigned short)ch == 13 && *text == 10) { ++text; if (!--count) goto finish; }
        while (n < count) {
            ch = text[n];
            if ((unsigned short)ch == 10 || (unsigned short)ch == 13) { split = n; break; }
            if ((unsigned short)ch == 0) break;
            ++n;
        }
        if ((unsigned short)ch == 10 || (unsigned short)ch == 13) ++n;
        if (split != ~0u) {
            next = it;
            if (index < next.paragraphs->size) ++next.index;
            Buffer* q = FUN_0098C550(&next, format);
            q->FUN_00985E10(p->unkc);
            q->FUN_0098BD90((unsigned)table, p, offset, 0, p->size-offset);
            unsigned old = p->size-offset;
            p->FUN_0098B5C0((unsigned)table, text, offset, n, ref);
            index = it.index;
            if (old > 0) { p->FUN_0098AFC0(old); index = it.index; }
        }
        else p->FUN_0098B5C0((unsigned)table, text, offset, n, ref);
        if ((unsigned short)ch == 13 || (unsigned short)ch == 10) {
            Newline newline((unsigned char)((flags & 2) ? 13 : 10));
            if ((unsigned short)ch != newline.value) p->text[offset+n-1] = newline.value;
        }
        count -= n; total += n; text += n;
        p->position = position; position += p->size; offset = 0;
        if (index < it.paragraphs->size) ++index;
        } while (count > 0 && (unsigned short)ch != 0);
finish:
    while (!it.IsFinished()) {
        Buffer* p = it.paragraphs->data[index]; p->position = position; position += p->size;
        if (index < it.paragraphs->size) ++index;
    }
    FUN_0098CB70();
    if ((ref->flags & 0x100) && FUN_0090EEA0(&ref->unk14)) flags |= 1;
    return total;
}
