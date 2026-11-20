__forceinline void* operator new(unsigned int, void* p) { return p; }
class GFxTextParagraphFormat;
struct ParagraphFormatOps {
    void (__thiscall *AddRef)(GFxTextParagraphFormat* self);
};
struct Ptr {
    GFxTextParagraphFormat* p;
};
struct Entry {
    Ptr key;
    int unk4;
    int unk8;
};
struct Table {
    int unk0;
    unsigned mask;
    int unk8;
    int unkC;
    Entry entries[1];
};
struct HashSet {
    Table* table;
    int Find(const Ptr* key);
    void FUN_0098B710(const Ptr* key);
};

class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl();
    unsigned unk4;
    ParagraphFormatOps* unk8;
    int unkC;
};

class GFxTextParagraphFormat : public GRefCountBaseImpl {
public:
    GFxTextParagraphFormat(const GFxTextParagraphFormat& other);
    virtual ~GFxTextParagraphFormat();
    int unk10;
    short unk14;
    short unk16;
    short unk18;
    short unk1A;
    short unk1C;
    int unk20;
    int unk24;
    unsigned char unk28;
    short unk2A;
};

namespace GMemory { void* __stdcall Alloc(unsigned int size); }

__forceinline int lookup(HashSet* set, GFxTextParagraphFormat* format)
{
    Ptr key = { format };
    return set->Find(&key);
}

// Interns a paragraph format: returns an existing referenced entry or copies and inserts it.
// FUNCTION: 0x0098B850
GFxTextParagraphFormat* __fastcall FUN_0098B850(void* self, void*, GFxTextParagraphFormat* volatile fmt)
{
    HashSet* set = (HashSet*)((char*)self + 0x14);
    GFxTextParagraphFormat* original = fmt;
    int idx = lookup(set, original);
    if (idx >= 0) {
        Entry* e = &set->table->entries[idx];
        if (e) {
            e->key.p->unk8->AddRef(e->key.p);
            return e->key.p;
        }
    }
    GFxTextParagraphFormat* n = (GFxTextParagraphFormat*)GMemory::Alloc(0x2c);
    if (n) {
        // Allocation markers, overwritten by the copy constructor.
        n->unk4 = 0x56471e89;
        n->unk8 = (ParagraphFormatOps*)0x9fe1234a;
        n = new (n) GFxTextParagraphFormat(*original);
    } else {
        n = 0;
    }
    fmt = n;
    set->FUN_0098B710((const Ptr*)&fmt);
    return n;
}
