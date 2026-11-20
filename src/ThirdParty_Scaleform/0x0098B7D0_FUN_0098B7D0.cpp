struct GFxTextFormat;
struct Ops { void (__thiscall *addref)(GFxTextFormat*); };
struct GFxTextFormat { int unk0; unsigned unk4; Ops* unk8; int pad[8]; GFxTextFormat(const GFxTextFormat&) throw(); };
struct Key { GFxTextFormat* p; };
struct Entry { GFxTextFormat* p; int unk4, unk8; };
struct Table { int pad[4]; Entry entries[1]; };
struct Container { Table* unk0; int FUN_00986D30(Key*); void FUN_0098B650(GFxTextFormat**); };
namespace GMemory { void* __stdcall Alloc(unsigned); }
__forceinline void* operator new(unsigned, void* p) { return p; }
__forceinline int lookup(Container* c, GFxTextFormat* p) { Key k = {p}; return c->FUN_00986D30(&k); }
// Finds an existing text format or creates and inserts a copy.
// FUNCTION: 0x0098B7D0
GFxTextFormat* __fastcall FUN_0098B7D0(void* self, void*, GFxTextFormat* volatile format) {
    Container* container = (Container*)((char*)self + 0x10);
    GFxTextFormat* original = format;


    int index = lookup(container, original);

    if (index >= 0) {
        Entry* entry = &container->unk0->entries[index];
        if (entry) {
            entry->p->unk8->addref(entry->p);
            return entry->p;
        }
    }
    GFxTextFormat* p = (GFxTextFormat*)GMemory::Alloc(0x2c);
    if (p) {
        // Allocation markers, overwritten by the copy constructor.
        p->unk4 = 0x56471e89;
        p->unk8 = (Ops*)0x9fe1234a;
        p = new (p) GFxTextFormat(*original);
    } else p = 0;
    format = p;
    container->FUN_0098B650((GFxTextFormat**)&format);
    return p;
}
