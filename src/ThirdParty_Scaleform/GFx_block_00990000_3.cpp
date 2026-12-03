// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxTextDocView.h"

struct GFxTextDocViewVScrollAccessor : public GFxTextDocView
{
    UInt GetFirstVisibleLine() const
    {
        return LineBuffer.GetFirstVisibleLineIndex();
    }
    void SetFirstVisibleLine(UInt vscroll)
    {
        LineBuffer.SetFirstVisibleLine(vscroll);
    }
};

// From src/ThirdParty_Scaleform/0x00991C50_FUN_00991C50.cpp
// FUNCTION: 0x00991C50
bool __fastcall FUN_00991C50(GFxTextDocViewVScrollAccessor *self, void *, UInt vscroll)
{
    bool rv = false;
    UInt maxVScroll = self->GetMaxVScroll();
    if (vscroll > maxVScroll)
        vscroll = maxVScroll;
    if (self->GetFirstVisibleLine() != vscroll)
    {
        self->SetFirstVisibleLine(vscroll);
        if (self->GetDocumentListener())
            self->GetDocumentListener()->View_OnVScroll(*self, vscroll);
        rv = true;
    }
    return rv;
}
