// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxEditTextCharacter.h"

// Forwards View_OnMaxScrollChanged (slot 4) to the onScroller handler FUN_00927F90.
// FUNCTION: 0x009281F0
void GFxEditTextCharacter::TextDocumentListener::View_OnMaxScrollChanged(GFxTextDocView& view)
{
    FUN_00927F90(view);
}
