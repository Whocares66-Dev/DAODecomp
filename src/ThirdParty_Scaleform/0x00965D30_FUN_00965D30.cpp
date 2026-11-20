typedef struct {
    char pad0[0x10];
    int unk10;
    char pad14[4];
    char unk18;
} EntryLayout;
typedef int (__thiscall *Query)(void*);
typedef struct { Query* vtable; } InterfaceLayout;
typedef struct {
    char pad0[0x98];
    InterfaceLayout* unk98;
    char pad9C[0x110];
    EntryLayout* unk1AC;
} ObjectLayout;
// Returns the cached value when available, otherwise queries the interface.
// FUNCTION: 0x00965D30
int __fastcall FUN_00965D30(ObjectLayout* self) {
    EntryLayout* entry = self->unk1AC;
    if (entry && !entry->unk18)
        return entry->unk10;
    return self->unk98->vtable[9](self->unk98);
}
