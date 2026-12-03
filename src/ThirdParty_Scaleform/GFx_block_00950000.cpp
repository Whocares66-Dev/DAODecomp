// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxMovieDef.h"

// FUNCTION: 0x00951580 GFxCharPosInfo::operator=
static void Emit_GFxCharPosInfo_Assign(GFxCharPosInfo *dst, const GFxCharPosInfo &src)
{
    *dst = src;
}
__declspec(selectany) void (*keep_GFxCharPosInfo_Assign)(GFxCharPosInfo *,
                                                         const GFxCharPosInfo &) = Emit_GFxCharPosInfo_Assign;

// FUNCTION: 0x00951620
void GFxSetBackgroundColor::Read(GFxLoadProcess *p)
{
    p->GetStream()->ReadRgb(&Color);
    p->LogParse("  SetBackgroundColor: (%d %d %d)\n", Color.GetRed(), Color.GetGreen(), Color.GetBlue());
}

// FUNCTION: 0x009520E0 std::ghash_set::find_index_core
template SPInt GASStringHash<GFxMovieRoot::InvokeAliasInfo>::container::find_index_core<GASString>(const GASString &,
                                                                                                   size_t) const;
