#include "GFxStyledText.h"  // verified class header (tools/adopt.py)

// The shared header omits these two nonvirtual text routines.
struct GFxStyledTextMethods : GFxStyledText {
    unsigned FUN_0098C950(const wchar_t*, unsigned, int, GFxTextFormat*, GFxTextParagraphFormat*);
    void FUN_0098D380(const wchar_t*, unsigned, GFxTextFormat*, GFxTextParagraphFormat*);
};

// Forwards wide text and formatting to the general text routine with mode 1.
// FUNCTION: 0x0098D380
void GFxStyledTextMethods::FUN_0098D380(const wchar_t* text, unsigned length,
    GFxTextFormat* format, GFxTextParagraphFormat* paragraphFormat)
{
    FUN_0098C950(text, length, 1, format, paragraphFormat);
}
