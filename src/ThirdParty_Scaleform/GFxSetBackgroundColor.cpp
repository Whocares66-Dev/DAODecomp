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

// FUNCTION: 0x0094EF30
void GFxSetBackgroundColor::Execute(GFxSprite *m)
{
    // Only the _level0 movie takes its background color from the tag, once.
    if (m->IsLevelsMovie() && m->GetLevel() == 0)
    {
        GFxMovieRoot *proot = m->GetMovieRoot();
        if (!proot->IsBackgroundSetByTag())
        {
            Float alpha = Float(proot->GetBackgroundAlpha() * 255.0);
            Color.SetAlpha(UByte(SInt(alpha + 0.5)));
            proot->SetBackgroundColorByTag(Color);
        }
    }
}

// FUNCTION: 0x00951620
void GFxSetBackgroundColor::Read(GFxLoadProcess *p)
{
    p->GetStream()->ReadRgb(&Color);
    p->LogParse("  SetBackgroundColor: (%d %d %d)\n", Color.GetRed(), Color.GetGreen(), Color.GetBlue());
}
