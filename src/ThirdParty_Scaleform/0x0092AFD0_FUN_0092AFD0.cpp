struct GFxEditTextCharacterDef {
    char pad0[0x50];
    unsigned char : 5;
    unsigned char bit : 1;
};

struct GFxTextEditorKit {
    char pad0[0x64];
    unsigned char : 1;
    unsigned char bit : 1;
};

struct GFxTextDocView {
    char pad0[0x11c];
    GFxTextEditorKit* editorKit;
};

class GFxEditTextCharacter {
public:
    char pad0[0x98];
    GFxEditTextCharacterDef* definition;
    GFxTextDocView* view;
    char padA0[0x24];
    unsigned short flagsC4;

    int FUN_0092AFD0();
};

// Returns 1 for the local flag, otherwise 2 or 0 according to the editor kit or text definition.
// FUNCTION: 0x0092AFD0
int GFxEditTextCharacter::FUN_0092AFD0() {
    unsigned char localFlags = static_cast<unsigned char>(flagsC4 >> 5);
    if (localFlags & 1)
        return 1;

    GFxTextDocView* document = view;
    GFxTextEditorKit* kit = document->editorKit;
    return (kit ? kit->bit : definition->bit) ? 2 : 0;
}
