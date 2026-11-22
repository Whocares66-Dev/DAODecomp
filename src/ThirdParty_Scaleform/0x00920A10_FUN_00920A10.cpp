#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
struct TextDocument;
struct GFxEditTextCharacter {
    void FUN_0097B3D0(TextDocument* document);
    struct TextDocumentListener {
        void* vfunction10(TextDocument* document);
    };
};
int** __fastcall FUN_0090F280(int** p);

// FUNCTION: 0x00920A10
void* GFxEditTextCharacter::TextDocumentListener::vfunction10(TextDocument* document) {
    FUN_0090F280((int**)document);
    ((GFxEditTextCharacter*)((char*)this - 0xd4))->FUN_0097B3D0(document);
    return document;
}
