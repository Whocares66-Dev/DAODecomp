// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxTagLoaders.h"

// FUNCTION: 0x00910C80
void GSTDCALL GFx_SpriteLoader(GFxLoadProcess* p, const GFxTagInfo& tagInfo)
{
    GUNUSED(tagInfo);
    GFxResourceId characterId(p->ReadU16());
    p->LogParse("  sprite\n  char id = %d\n", characterId.GetIdIndex());
    GPtr<GFxSpriteDef> ch = *new GFxSpriteDef(p->GetDataDef_Unsafe());
    ch->Read(p, characterId);
    p->AddCharacter(characterId, ch);
}
