struct GFxTextParagraphFormat;
typedef struct { int unk0, unk4; void* unk8; } CallbackObject;
typedef struct { void* unk0; void (__fastcall *unk4)(CallbackObject*, int); } CallbackTable;
typedef struct { CallbackObject* FUN_0098B850(GFxTextParagraphFormat*); } FormatResult;
typedef struct {
    int pad0[8];
    CallbackObject* unk20;
    void* FUN_00989E90();
    void FUN_0098C0B0(GFxTextParagraphFormat*);
} FormatOwner;
// Replaces the stored format and releases the previous one.
// FUNCTION: 0x0098C0B0
void FormatOwner::FUN_0098C0B0(GFxTextParagraphFormat* format) {
    CallbackObject* result = ((FormatResult*)FUN_00989E90())->FUN_0098B850(format);
    if (unk20) ((CallbackTable*)unk20->unk8)->unk4(unk20, 0);
    unk20 = result;
}
