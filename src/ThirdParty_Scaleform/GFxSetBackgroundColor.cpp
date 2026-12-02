// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxTagLoaders.h"

// FUNCTION: 0x00911A00
void GSTDCALL GFx_SetBackgroundColorLoader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    GUNUSED(tagInfo);
    GFxSetBackgroundColor *t = p->AllocTag<GFxSetBackgroundColor>();
    t->Read(p);
    p->AddExecuteTag(t);
}

// HACK(0x0094EF30): the by-value inline call sets up ECX before the alpha math, as in the exe
static __forceinline void SetTagBackgroundColor(GFxMovieRoot *proot, const GColor color)
{
    proot->SetBackgroundColor(color);
}

// FUNCTION: 0x0094EF30
void GFxSetBackgroundColor::Execute(GFxSprite *m)
{
    // Only the _level0 movie takes its background color from the tag, once.
    if (m->IsLevelsMovie() && m->GetLevel() == 0)
    {
        GFxMovieRoot *proot = m->GetMovieRoot();
        if (!proot->BackgroundSetByTag)
        {
            Float alpha = Float(proot->GetBackgroundAlpha() * 255.0);
            Color.SetAlpha(UByte(SInt(alpha + 0.5)));
            SetTagBackgroundColor(proot, Color); // HACK(0x0094EF30)
            proot->BackgroundSetByTag = true;
        }
    }
}
