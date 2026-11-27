// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxSprite.h"

#pragma inline_depth(0)
GRectF GetSpriteFrameRect(const GFxSpriteDef& sprite)
{
    return sprite.GFxSpriteDef::GetFrameRect();
}
#pragma inline_depth()

// FUNCTION: 0x0096BE20 GFxSpriteDef::GetLabeledFrame
#pragma inline_depth(0)
bool GetSpriteDefLabeledFrame(GFxSpriteDef& sprite, const char* name, UInt* frame, bool translateNumbers)
{
    return sprite.GFxSpriteDef::GetLabeledFrame(name, frame, translateNumbers);
}
#pragma inline_depth()

// FUNCTION: 0x0096BE50 GFxSpriteDef::GetFrameRate
#pragma inline_depth(0)
Float GetSpriteDefFrameRate(const GFxSpriteDef& sprite)
{
    return sprite.GFxSpriteDef::GetFrameRate();
}
#pragma inline_depth()

// FUNCTION: 0x0096BE70 GFxSpriteDef::GetFileURL
#pragma inline_depth(0)
const char* GetSpriteDefFileURL(const GFxSpriteDef& sprite)
{
    return sprite.GFxSpriteDef::GetFileURL();
}
#pragma inline_depth()

// FUNCTION: 0x0096BE80 GFxSpriteDef::SetLoadingPlaylistFrame
#pragma inline_depth(0)
void SetSpriteDefLoadingPlaylistFrame(GFxSpriteDef& sprite, const GFxSpriteDef::Frame& frame)
{
    sprite.GFxSpriteDef::SetLoadingPlaylistFrame(frame);
}
#pragma inline_depth()

// FUNCTION: 0x0096BEA0 GFxSpriteDef::GetPlaylist
#pragma inline_depth(0)
const GFxSpriteDef::Frame GetSpriteDefPlaylist(const GFxSpriteDef& sprite, int frame)
{
    return sprite.GFxSpriteDef::GetPlaylist(frame);
}
#pragma inline_depth()

// FUNCTION: 0x0096BEC0 GFxSpriteDef::GetFrameRect
