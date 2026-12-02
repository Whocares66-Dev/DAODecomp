// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxSprite.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxLoaderImpl.h"

#pragma inline_depth(0)
GRectF GetSpriteFrameRect(const GFxSpriteDef &sprite)
{
    return sprite.GFxSpriteDef::GetFrameRect();
}
#pragma inline_depth()

static __forceinline GFx_TagLoaderFunction FindSpriteTagLoader(UInt tag)
{
    if (tag < GFxTag_SWF_TagTableEnd)
        return GFx_SWF_TagLoaderTable[tag];

    // The game's table extends through DefineCompactedFont (1005).
    extern GFx_TagLoaderFunction GFx_GFX_TagLoaderTable[];
    const UInt defineCompactedFont = 1005;
    if (tag - GFxTag_GFX_TagTableBegin <= defineCompactedFont - GFxTag_GFX_TagTableBegin)
        return GFx_GFX_TagLoaderTable[tag - GFxTag_GFX_TagTableBegin];

    return 0;
}

// The tags live in the loader's tag memory: they are destroyed, not freed.
// FUNCTION: 0x0095BA00
void GFxTimelineDef::Frame::DestroyTags()
{
    for (UInt i = 0; i < TagCount; i++)
        pTagPtrList[i]->~GASExecuteTag();
    pTagPtrList = 0;
    TagCount = 0;
}

// FUNCTION: 0x0096AE60
void GFxSpriteDef::Read(GFxLoadProcess *load, GFxResourceId characterId)
{
    GFxStream *stream = load->GetStream();
    UInt32 tagEnd = stream->GetTagEndPosition();
    load->EnterSpriteDef(this);

    FrameCount = stream->ReadU16();
    if (FrameCount < 1)
        FrameCount = 1;
    Playlist.resize(FrameCount);
    stream->LogParse("  frames = %d\n", FrameCount);
    LoadingFrame = 0;

    while ((UInt32)stream->Tell() < tagEnd)
    {
        GFxTagInfo tag;
        GFxTagType type = stream->OpenTag(&tag);
        if (type == GFxTag_EndFrame)
        {
            if (LoadingFrame == (int)Playlist.size())
                Playlist.resize(Playlist.size() + 1);

            load->CommitFrameTags();
            stream->LogParse("  ShowFrame (sprite, char id = %d)\n", characterId.GetIdIndex());
            ++LoadingFrame;
        }
        else if (GFx_TagLoaderFunction loader = FindSpriteTagLoader(type))
        {
            loader(load, tag);
        }
        else
        {
            stream->LogParse("*** no tag loader for type %d\n", type);
        }

        stream->CloseTag();
    }

    if (load->FrameTagsAvailable())
        load->CommitFrameTags();

    load->LeaveSpriteDef();
    stream->LogParse("  -- sprite END, char id = %d --\n", characterId.GetIdIndex());
}

// FUNCTION: 0x0096B000
void GFxSpriteDef::InitEmptyClipDef()
{

    FrameCount = 1;
    Playlist.resize(FrameCount);
}

// FUNCTION: 0x0096BD40
GFxSpriteDef::~GFxSpriteDef()
{

    UInt iVar;
    for (iVar = 0; iVar < Playlist.size(); iVar++)
        Playlist[iVar].DestroyTags();
    delete pScale9Grid;
}

// FUNCTION: 0x0096BDE0 GFxSpriteDef::GetWidth

// FUNCTION: 0x0096BE10 GFxSpriteDef::GetSWFFlags

// FUNCTION: 0x0096BE20 GFxSpriteDef::GetLabeledFrame
#pragma inline_depth(0)
bool GetSpriteDefLabeledFrame(GFxSpriteDef &sprite, const char *name, UInt *frame, bool translateNumbers)
{
    return sprite.GFxSpriteDef::GetLabeledFrame(name, frame, translateNumbers);
}
#pragma inline_depth()

// FUNCTION: 0x0096BE40 GFxSpriteDef::GetResourceTypeCode

// FUNCTION: 0x0096BE50 GFxSpriteDef::GetFrameRate
#pragma inline_depth(0)
Float GetSpriteDefFrameRate(const GFxSpriteDef &sprite)
{
    return sprite.GFxSpriteDef::GetFrameRate();
}
#pragma inline_depth()

// FUNCTION: 0x0096BE60 GFxSpriteDef::GetFileBytes
#pragma inline_depth(0)
UInt32 EmitSpriteDefGetFileBytes(const GFxSpriteDef &sprite)
{
    return sprite.GFxSpriteDef::GetFileBytes();
}
#pragma inline_depth()

// FUNCTION: 0x0096BE70 GFxSpriteDef::GetFileURL
#pragma inline_depth(0)
const char *GetSpriteDefFileURL(const GFxSpriteDef &sprite)
{
    return sprite.GFxSpriteDef::GetFileURL();
}
#pragma inline_depth()

// FUNCTION: 0x0096BE80 GFxSpriteDef::SetLoadingPlaylistFrame
#pragma inline_depth(0)
void SetSpriteDefLoadingPlaylistFrame(GFxSpriteDef &sprite, const GFxSpriteDef::Frame &frame)
{
    sprite.GFxSpriteDef::SetLoadingPlaylistFrame(frame);
}
#pragma inline_depth()

// FUNCTION: 0x0096BEA0 GFxSpriteDef::GetPlaylist
#pragma inline_depth(0)
const GFxSpriteDef::Frame GetSpriteDefPlaylist(const GFxSpriteDef &sprite, int frame)
{
    return sprite.GFxSpriteDef::GetPlaylist(frame);
}
#pragma inline_depth()

// FUNCTION: 0x0096BEC0 GFxSpriteDef::GetFrameRect

// FUNCTION: 0x0096C6C0 GFxSpriteDef::`scalar deleting destructor'

// FUNCTION: 0x0096C6E0 std::ghash_set::set
template void GFxStringHash<UInt>::container::set<
    GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor>::node_ref>(
    const GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor>::node_ref &);

// FUNCTION: 0x0096D530
GFxCharacter *GFxSpriteDef::CreateCharacterInstance(GFxASCharacter *arentArg, GFxResourceId idArg,
                                                    GFxMovieDefImpl *bindingImplArg)
{

    GFxSprite *siVar = new GFxSprite(this, bindingImplArg, arentArg->GetMovieRoot(), arentArg, idArg);
    return siVar;
}
