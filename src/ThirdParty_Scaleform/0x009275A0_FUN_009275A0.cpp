#include "GFxTextEditorKit.h"  // verified class header (tools/adopt.py)
// The document-view header declares separate implementation helper types.
#define GRefCountBaseImpl DocViewRefCountBaseImpl
#define GRefCountBase DocViewRefCountBase
#define Obj DocViewObj
#include "GFxTextDocView.h"  // verified class header (tools/adopt.py)
#undef Obj
#undef GRefCountBase
#undef GRefCountBaseImpl

struct GFxTextDocViewOperations : GFxTextDocView {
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
    if (view->p11c.p) {
        length = static_cast<GFxTextDocViewOperations*>(view)->FUN_00991030(text, start, end, length);
        reinterpret_cast<GFxTextEditorKit*>(view->p11c.p)->FUN_00999880(start + length, false);
        FUN_00927440();
    }
}
