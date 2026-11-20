struct GFxTextParagraphFormat;
typedef struct {
    void (__thiscall **vtable)(void*, int);
    int pad[3];
    struct { void FUN_0098BF30(GFxTextParagraphFormat*, int, int); } *unk10;
} Object;
// Applies a paragraph format and notifies the object.
// FUNCTION: 0x00990DF0
void __fastcall FUN_00990DF0(Object* self, void*, GFxTextParagraphFormat* format, int a, int b)
{
    self->unk10->FUN_0098BF30(format, a, b);
    self->vtable[1](self, 1);
}
