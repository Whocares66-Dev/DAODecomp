struct GFxTextEditorKit {
    char pad0[0x64];
    unsigned char : 1;
    unsigned char unk64Bit1 : 1;
};

struct GFxTextDocView {
    char pad0[0x11c];
    GFxTextEditorKit* editorKit;

    int FUN_00996600();
    unsigned FUN_009918A0();
    bool FUN_00991C50(unsigned position);
};

struct GFxMovieRoot {
    char pad0[0x9ca];
    bool unk9CA;
};

class GFxEditTextCharacter {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual GFxMovieRoot* vfunction17();

    char pad04[0x94];
    struct {
        char pad0[0x50];
        unsigned char : 5;
        unsigned char unk50Bit5 : 1;
    } *unk98;
    GFxTextDocView* view;
    char padA0[0x24];
    unsigned short unkC4;

    bool FUN_0092B3A0(int amount);
};

// Moves the text position backward, clamps it to the allowed range and marks the movie dirty.
// FUNCTION: 0x0092B3A0
bool GFxEditTextCharacter::FUN_0092B3A0(int amount)
{
    if ((unsigned char)(unkC4 >> 7) & 1) {
        GFxTextEditorKit* kit = view->editorKit;
        if (kit ? kit->unk64Bit1 : unk98->unk50Bit5) {
            int pos = view->FUN_00996600() - amount;
            if (pos < 0)
                pos = 0;
            if (pos > (int)view->FUN_009918A0())
                pos = view->FUN_009918A0();
            view->FUN_00991C50(pos);
            GFxMovieRoot* root = vfunction17();
            if (root)
                root->unk9CA = true;
            return true;
        }
    }
    return false;
}
