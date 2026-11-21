struct GFxTextEditorKit {
    void FUN_00999880(unsigned position, bool selecting);
};

struct GFxTextDocView {
    char pad0[0x11c];
    GFxTextEditorKit* editorKit;

    unsigned FUN_00991030(const wchar_t* text, unsigned start, unsigned end, unsigned length);
};

struct GFxEditTextCharacter {
    char pad0[0x9c];
    GFxTextDocView* view;

    void FUN_009275A0(const wchar_t* text, unsigned start, unsigned end, unsigned length);
    void FUN_00927440();
};

// Replaces the text range, moves the cursor past the insertion, and sends onChanged.
// FUNCTION: 0x009275A0
void GFxEditTextCharacter::FUN_009275A0(const wchar_t* text, unsigned start, unsigned end, unsigned length)
{
    if (view->editorKit) {
        length = view->FUN_00991030(text, start, end, length);
        view->editorKit->FUN_00999880(start + length, false);
        FUN_00927440();
    }
}
