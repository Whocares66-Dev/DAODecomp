class GFxTextDocView {
public:
    class DocumentText {
    public:
        char pad0[0x2c];
        struct {
            struct {
                void* slot0;
                void (__thiscall *slot1)(void*, int);
            } *vtable;
        } *unk2C;
        void FUN_00990AA0(int, int, int);
    };
};

// Calls slot 1 of the object at offset 0x2c with argument 2.
// FUNCTION: 0x00990AA0
void GFxTextDocView::DocumentText::FUN_00990AA0(int, int, int)
{
    unk2C->vtable->slot1(unk2C, 2);
}
