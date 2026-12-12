// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
// The sprite object of GFx 2.2.61 (exe 0x00964D90..0x0096EB80), functions in exe order: GFxSprite, GFxSpriteDef,
// the movie clip's ActionScript object and prototype, and the header-inline COMDATs the object emits first.
#include "gfx/GFxSprite.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxButton.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxTransform.h"
#include "gfx/GFxFontResource.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxMorphCharacter.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxMatrix.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxStyles.h"
#include "gfx/GFxDlist.h"
#include "gfx/GFxPlayer.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxBitmapData.h"
#include "gfx/GRefCount.h"
#include "gfx/GFxPlayerImpl.h"
#include "GFile.h"
#include "gfx/GMemory.h"
#include "gfx/GFxCharacter.h"
#include <string.h>
#include <float.h>
#include <stdlib.h>
#ifdef GFC_MATH_H
#include GFC_MATH_H
#else
#include <math.h>
#endif
#if defined(GFC_OS_WIN32)
#define GFX_FLASH_VERSION "WIN 8,0,0,0"
#elif defined(GFC_OS_MAC)
#define GFX_FLASH_VERSION "MAC 8,0,0,0"
#elif defined(GFC_OS_LINUX)
#define GFX_FLASH_VERSION "LINUX 8,0,0,0"
#elif defined(GFC_OS_XBOX360)
#define GFX_FLASH_VERSION "XBOX360 8,0,0,0"
#elif defined(GFC_OS_XBOX)
#define GFX_FLASH_VERSION "XBOX 8,0,0,0"
#elif defined(GFC_OS_PSP)
#define GFX_FLASH_VERSION "PSP 8,0,0,0"
#elif defined(GFC_OS_PS2)
#define GFX_FLASH_VERSION "PS2 8,0,0,0"
#elif defined(GFC_OS_PS3)
#define GFX_FLASH_VERSION "PS3 8,0,0,0"
#else
#define GFX_FLASH_VERSION "GFX 8,0,0,0"
#endif

bool GFxSpriteDef::DefPointTestLocal(const GPointF &ptArg, bool testShapeArg, const GFxCharacter *instArg) const
{
    GUNUSED3(ptArg, testShapeArg, instArg);
    return false;
}

static inline GFx_TagLoaderFunction FindSpriteTagLoader(UInt tag)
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

// Shared ICF stub folded to 0x0042F990.
// FUNCTION: 0x0042F990
GFxMovieRoot *GFxSprite::GetMovieRoot() const
{
    return pRoot;
}

// FUNCTION: 0x00964D90 GFxASCharacter::SetFocusRectFlag

// FUNCTION: 0x00964DC0
GFxSprite::UserDataHolder::UserDataHolder(GASStringContext *psc)
    : UserDataString(psc->pContext->CreateString(static_cast<const char *>(0))), UserDataFloat(0)
{
}

// FUNCTION: 0x00964E00 GFxSprite::SetLockRoot

// rendererFloat: keeps the value and points the renderer data at it.
// FUNCTION: 0x00964E30
void GFxSprite::SetRendererFloat(Float value)
{
    if (!pUserDataHolder)
        pUserDataHolder = new UserDataHolder(ASEnvironment.GetSC());
    pUserDataHolder->UserDataFloat = value;
    pUserDataHolder->RenUserData.Flags |= GRenderer::UserData::Data_Float;
    pUserDataHolder->RenUserData.pFloat = &pUserDataHolder->UserDataFloat;
}

// FUNCTION: 0x00964E90
void GFxSprite::SetDirtyFlag()
{
    pRoot->SetDirtyFlag();
}

// FUNCTION: 0x00964EA0
void GFxSprite::SetRootNodeLoadingStat(UInt bytesLoadedArg, UInt loadingFrameArg)
{
    if (pRootNode)
    {
        pRootNode->BytesLoaded = bytesLoadedArg;
        pRootNode->LoadingFrame = pRootNode->ImportFlag ? 0 : loadingFrameArg;
    }
}

// FUNCTION: 0x00964ED0
void GFxSprite::ClearDisplayList()
{
    DisplayList.Clear();
    SetDirtyFlag();
}

// FUNCTION: 0x00964EF0
GFxASCharacter *GFxSprite::GetLevelMovie(SInt levelArg) const
{
    return pRoot->GetLevelMovie(levelArg);
}

// FUNCTION: 0x00964F00
GFxASCharacter *GFxSprite::GetASRootMovie() const
{

    if (!GetParent() || (IsLoadedSeparately() && IsLockRoot()))
    {

        return const_cast<GFxSprite *>(this);
    }

    if (IsUnloaded())
    {
        GFC_DEBUG_WARNING(1, "GetASRootMovie called on unloaded sprite");
        return pRoot->GetLevelMovie(0);
    }

    return GetParent()->GetASRootMovie();
}

GFxMovieDefImpl *GFxSprite::GetResourceMovieDef() const
{

    return pDefImpl.GetPtr();
}

// FUNCTION: 0x00964F40
UInt32 GFxSprite::GetBytesLoaded() const
{
    const GFxASCharacter *charVar = this;

    while (charVar)
    {
        const GFxSprite *spriteVar = charVar->ToSprite();
        if (spriteVar && spriteVar->pRootNode)
            return spriteVar->pRootNode->BytesLoaded;
        charVar = charVar->GetParent();
    }

    return 0;
}

void GFxSprite::OnIntervalTimer(void *timerArg)
{
    GUNUSED(timerArg);
}

// FUNCTION: 0x00964F80
void GFxSprite::SetLevel(SInt level)
{
    Level = level;

    char name[64] = "";
    gfc_sprintf(name, 64, "_level%d", level);
    SetName(ASEnvironment.CreateString(name));
}

// FUNCTION: 0x00965020 `GFx_InitObjectMembers'::`2'::InitVisitor::Visit

void GFxSprite::ExecuteRemoveTags(UInt frameArg)
{
    GASSERT(frameArg != UInt(~0));
    GASSERT(frameArg < GetLoadingFrame());

    const Frame laylistVar = pDef->GetPlaylist(frameArg);
    for (UInt iVar = 0; iVar < laylistVar.GetTagCount(); iVar++)
    {
        GASExecuteTag *eVar = laylistVar.GetTag(iVar);
        if (eVar->IsRemoveTag())
        {
            eVar->ExecuteState(this);
        }
    }
    SetDirtyFlag();
}

// FUNCTION: 0x00965050
void GFxSprite::MoveDisplayObject(const GFxCharPosInfo &osArg)
{
    DisplayList.MoveDisplayObject(osArg);
    SetDirtyFlag();
}

GFxResourceId GFxSprite::GetIdAtDepth(int depthArg)
{
    GFxCharacter *chVar = GetCharacterAtDepth(depthArg);
    return chVar ? chVar->GetId() : GFxResourceId();
}

UInt32 GFxSprite::GetStandardMemberBitMask() const
{

    return UInt32(M_BitMask_PhysicalMembers | M_BitMask_CommonMembers | (1 << M_target) | (1 << M_droptarget) |
                  (1 << M_url) | (1 << M_blendMode) | (1 << M_cacheAsBitmap) | (1 << M_filters) | (1 << M_focusrect) |
                  (1 << M_enabled) | (1 << M_trackAsMenu) | (1 << M_lockroot) | (1 << M_tabEnabled) |
                  (1 << M_tabIndex) | (1 << M_useHandCursor) | (1 << M_quality) | (1 << M_highquality) |
                  (1 << M_soundbuftime) | (1 << M_xmouse) | (1 << M_ymouse) |

                  (1 << M_currentframe) | (1 << M_totalframes) | (1 << M_framesloaded));
}

// FUNCTION: 0x00965070
void GFxSprite::ReplaceDisplayObject(const GFxCharPosInfo &osArg, GFxCharacter *chArg, const GASString &nameArg)
{
    GASSERT(chArg != NULL);
    if (!nameArg.IsEmpty())
        chArg->SetName(nameArg);

    const GFxASCharacter *arentVar = chArg->GetParent();
    while (arentVar)
    {
        if (arentVar->GetScale9Grid())
        {
            chArg->SetScale9GridExists(true);
            chArg->PropagateScale9GridExists();
            break;
        }
        arentVar = arentVar->GetParent();
    }

    DisplayList.ReplaceDisplayObject(osArg, chArg);

    if (!nameArg.IsEmpty() && chArg->IsASCharacter())
        GetMovieRoot()->ResolveStickyVariables(chArg->ToASCharacter());
    SetDirtyFlag();
}

// FUNCTION: 0x00965110
void GFxSprite::RemoveDisplayObject(SInt depthArg, GFxResourceId idArg)
{
    DisplayList.RemoveDisplayObject(depthArg, idArg);
    SetDirtyFlag();
}

// FUNCTION: 0x00965140
bool GFxSprite::ReplaceChildCharacterOnLoad(GFxASCharacter *oldCharArg, GFxASCharacter *newCharArg)
{
    if (!ReplaceChildCharacter(oldCharArg, newCharArg))
        return false;

    newCharArg->OnEventLoad();
    GetMovieRoot()->DoActions();
    SetDirtyFlag();
    return true;
}

// FUNCTION: 0x00965190
GFxASCharacter *GFxSprite::GetRelativeTarget(const GASString &nameArg, bool first_callArg)
{
    bool caseSensitiveVar = IsCaseSensitive();
    GASEnvironment &eVar = ASEnvironment;

    if (nameArg.IsBuiltin())
    {

        if (caseSensitiveVar)
        {
            if (eVar.GetBuiltin(GASBuiltin_dot_) == nameArg || eVar.GetBuiltin(GASBuiltin_this) == nameArg)
            {
                return this;
            }
            else if (eVar.GetBuiltin(GASBuiltin_dotdot_) == nameArg || eVar.GetBuiltin(GASBuiltin__parent) == nameArg)
            {
                return GetParent();
            }
            else if (eVar.GetBuiltin(GASBuiltin__root) == nameArg)
            {
                return GetASRootMovie();
            }
        }
        else
        {
            nameArg.ResolveLowercase();
            if (eVar.GetBuiltin(GASBuiltin_dot_) == nameArg ||
                eVar.GetBuiltin(GASBuiltin_this).CompareBuiltIn_CaseInsensitive_Unchecked(nameArg))
            {
                return this;
            }
            else if (eVar.GetBuiltin(GASBuiltin_dotdot_) == nameArg ||
                     eVar.GetBuiltin(GASBuiltin__parent).CompareBuiltIn_CaseInsensitive_Unchecked(nameArg))
            {
                return GetParent();
            }
            else if (eVar.GetBuiltin(GASBuiltin__root).CompareBuiltIn_CaseInsensitive_Unchecked(nameArg))
            {
                return GetASRootMovie();
            }
        }
    }

    if (nameArg[0] == '_' && first_callArg)
    {

        const char *tailVar = 0;
        SInt levelIndexVar = GFxMovieRoot::ParseLevelName(nameArg.ToCStr(), &tailVar, caseSensitiveVar);
        if ((levelIndexVar != -1) && !*tailVar)
            return pRoot->GetLevelMovie(levelIndexVar);
    }

    return DisplayList.GetCharacterByName(eVar.GetSC(), nameArg);
}

void GFxSprite::OnEventIntervalTimer()
{
}

// FUNCTION: 0x009652D0
bool GFxSprite::OnButtonEvent(const GFxEventId &idArg)
{
    if (!IsEnabledFlagSet())
        return false;
    if (IsLevelsMovie())
        return false;

    bool handledVar = OnEvent(idArg);
    GFxASCharacter *parentVar;

    if (!handledVar && ((parentVar = GetParent()) != 0))
    {

        return parentVar->OnButtonEvent(idArg);
    }
    return false;
}

// FUNCTION: 0x00965320
bool GFxSprite::ExecuteBuffer(GASActionBuffer *actionbufferArg)
{
    if (!IsUnloaded())
    {
        actionbufferArg->Execute(GetASEnvironment());
        return true;
    }
    else
    {
    }
    return false;
}

// FUNCTION: 0x00965350
void GFxSprite::OnEventXmlsocketOnxml()
{
    GFC_DEBUG_WARNING(1, "OnEventXmlsocketOnxml: unimplemented");
    OnEvent(GFxEventId::Event_SockXML);
}

// FUNCTION: 0x00965390
void GFxSprite::OnEventLoadProgress()
{
    GFC_DEBUG_WARNING(1, "OnEventLoadProgress: unimplemented");
    OnEvent(GFxEventId::Event_LoadProgress);
}

// FUNCTION: 0x009653D0
void GFxSprite::VisitMembers(GASStringContext *scArg, MemberVisitor *visitorArg, UInt visitFlagsArg) const
{
    if (visitFlagsArg & VisitMember_ChildClips)
        DisplayList.VisitMembers(visitorArg, visitFlagsArg);
    GFxASCharacter::VisitMembers(scArg, visitorArg, visitFlagsArg);
}

// FUNCTION: 0x00965400
bool GFxSprite::DeleteMember(GASStringContext *scArg, const GASString &nameArg)
{
    if (GFxASCharacter::DeleteMember(scArg, nameArg))
        return true;
    return false;
}

void GFxSprite::OnInsertionAsLevel(int level)
{
    if (level == 0)
    {
        SetFocusRectFlag();
        return;
    }

    if (level > 0)
    {
        GFxASCharacter *root = GetLevelMovie(0);
        if (root)
            SetFocusRectFlag(root->IsFocusRectEnabled());
    }
}

// FUNCTION: 0x00965420 GFxSprite::OnInsertionAsLevel

// FUNCTION: 0x00965460
GFxSprite *GFxSprite::GetMask() const
{
    if (pMaskCharacter && !IsUsedAsMask())
        return pMaskCharacter;
    return NULL;
}

// FUNCTION: 0x009654D0
GFxSprite *GFxSprite::GetMaskOwner() const
{
    if (pMaskOwner && IsUsedAsMask())
        return pMaskOwner;
    return NULL;
}

// FUNCTION: 0x00965500
void GFxSprite::SetScale9Grid(const GFxScale9Grid *grArg)
{
    bool ropagateVar = (grArg != 0) != (pScale9Grid != 0);
    if (grArg == 0)
    {
        delete pScale9Grid;
        pScale9Grid = 0;
        SetScale9GridExists(false);
    }
    else
    {
        if (pScale9Grid == 0)
            pScale9Grid = new GFxScale9Grid;
        *pScale9Grid = *grArg;
        SetScale9GridExists(true);
    }
    if (ropagateVar)
        PropagateScale9GridExists();
    SetDirtyFlag();
}

// FUNCTION: 0x00965590
void GFxSprite::SetVisible(bool visibleArg)
{
    SetVisibleFlag(visibleArg);
    SetNoAdvanceGlobalFlag(!visibleArg && pRoot->IsNoInvisibleAdvanceFlagSet());
    SetDirtyFlag();
}

// FUNCTION: 0x009655F0
static GFxSprite *GFx_SpriteGetTarget(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = NULL;
    if (fnArg.ThisPtr == NULL)
    {
        spriteVar = static_cast<GFxSprite *>(fnArg.Env->GetTarget());
    }
    else
    {
        if (fnArg.ThisPtr->IsSprite())
            spriteVar = static_cast<GFxSprite *>(fnArg.ThisPtr);
    }

    return spriteVar;
}

// FUNCTION: 0x00965630
static GFxASCharacter *GFx_CharacterGetTarget(const GASFnCall &fnArg)
{
    GFxASCharacter *spriteVar = NULL;
    if (fnArg.ThisPtr == NULL)
    {
        spriteVar = fnArg.Env->GetTarget();
    }
    else
    {
        if (fnArg.ThisPtr->IsASCharacter())
            spriteVar = static_cast<GFxASCharacter *>(fnArg.ThisPtr);
    }

    return spriteVar;
}

// FUNCTION: 0x00965670
void GFx_SpritePlay(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;
    spriteVar->SetPlayState(GFxMovie::Playing);
}

// FUNCTION: 0x00965690
void GFx_SpriteStop(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;
    spriteVar->SetPlayState(GFxMovie::Stopped);
}

// FUNCTION: 0x009656B0
void GFx_SpritePrevFrame(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    int currentFrameVar = spriteVar->GetCurrentFrame();
    if (currentFrameVar > 0)
        spriteVar->GotoFrame(currentFrameVar - 1);
    spriteVar->SetPlayState(GFxMovie::Stopped);
}

// FUNCTION: 0x009656F0
void GFx_SpriteGetBytesLoaded(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    fnArg.Result->SetInt(spriteVar->GetBytesLoaded());
}

// FUNCTION: 0x00965730
void GFxSprite::SpriteSwapDepths(const GASFnCall &fnArg)
{
    GFxASCharacter *charVar = GFx_CharacterGetTarget(fnArg);
    if (charVar == NULL || fnArg.NArgs < 1)
        return;

    GFxSprite *parentVar = static_cast<GFxSprite *>(charVar->GetParent());
    const GASValue &argVar = fnArg.Arg(0);
    int depth2Var = 0;
    GFxASCharacter *targetVar = 0;
    GFxSprite *spriteVar = (charVar->IsSprite()) ? static_cast<GFxSprite *>(charVar) : 0;

    if (argVar.IsNumber())
    {
        depth2Var = ((int)argVar.ToNumber(fnArg.Env)) + 16384;

        if (depth2Var < 0)
            return;

        if (depth2Var > (2130690045 + 16384))
            return;
    }
    else
    {

        if (spriteVar)
        {
            GFxASCharacter *oldTargetVar = fnArg.Env->GetTarget();
            fnArg.Env->SetTarget(spriteVar);
            targetVar = fnArg.Env->FindTargetByValue(argVar);
            fnArg.Env->SetTarget(oldTargetVar);
        }
        else
            targetVar = fnArg.Env->FindTargetByValue(argVar);

        if (!targetVar || targetVar == charVar)
            return;

        if (parentVar != targetVar->GetParent())
            return;

        depth2Var = targetVar->GetDepth();
    }

    charVar->SetAcceptAnimMoves(0);

    if (parentVar && parentVar->DisplayList.SwapDepths(charVar->GetDepth(), depth2Var))
    {
        parentVar->SetDirtyFlag();
        if (targetVar)
            targetVar->SetAcceptAnimMoves(0);
    }
}

// FUNCTION: 0x00965840
void GFx_SpriteGetSWFVersion(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    fnArg.Result->SetInt(spriteVar->GetVersion());
}

// FUNCTION: 0x00965880
void GFx_SpriteStopDrag(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    spriteVar->GetMovieRoot()->StopDrag();
}

// FUNCTION: 0x009658B0
void GFx_SpriteLoadMovie(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    if (fnArg.NArgs > 0)
    {
        GFxLoadQueueEntry::LoadMethod lmVar = GFxLoadQueueEntry::LM_None;

        if (fnArg.NArgs > 1)
        {
            GASString strVar(fnArg.Arg(1).ToString(fnArg.Env).ToLower());
            if (strVar == "get")
                lmVar = GFxLoadQueueEntry::LM_Get;
            else if (strVar == "post")
                lmVar = GFxLoadQueueEntry::LM_Post;
        }

        GASString urlStrVar(fnArg.Arg(0).ToString(fnArg.Env));
        spriteVar->GetMovieRoot()->AddLoadQueueEntry(spriteVar, urlStrVar.ToCStr(), lmVar);
    }
}

// FUNCTION: 0x009659C0
void GFx_SpriteUnloadMovie(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    spriteVar->GetMovieRoot()->AddLoadQueueEntry(spriteVar, "");
}

// FUNCTION: 0x009659F0
void GFx_SpriteLoadVariables(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    if (fnArg.NArgs > 0)
    {
        GFxLoadQueueEntry::LoadMethod lmVar = GFxLoadQueueEntry::LM_None;

        if (fnArg.NArgs > 1)
        {
            GASString strVar(fnArg.Arg(1).ToString(fnArg.Env).ToLower());
            if (strVar == "get")
                lmVar = GFxLoadQueueEntry::LM_Get;
            else if (strVar == "post")
                lmVar = GFxLoadQueueEntry::LM_Post;
        }

        GASString urlStrVar(fnArg.Arg(0).ToString(fnArg.Env));
        spriteVar->GetMovieRoot()->AddVarLoadQueueEntry(spriteVar, urlStrVar.ToCStr(), lmVar);
    }
}

// FUNCTION: 0x00965B00
void GASMovieClipObject::commonInit()
{
    DynButtonHandlerCount = 0;
    HasButtonHandlers = 0;
}

// FUNCTION: 0x00965B10
static bool IsButtonEventName(GASStringContext *scArg, const GASString &nameArg)
{
    return (
        (scArg->GetBuiltin(GASBuiltin_onPress) == nameArg) || (scArg->GetBuiltin(GASBuiltin_onRelease) == nameArg) ||
        (scArg->GetBuiltin(GASBuiltin_onReleaseOutside) == nameArg) ||
        (scArg->GetBuiltin(GASBuiltin_onRollOver) == nameArg) || (scArg->GetBuiltin(GASBuiltin_onRollOut) == nameArg) ||
        (scArg->GetBuiltin(GASBuiltin_onDragOver) == nameArg) || (scArg->GetBuiltin(GASBuiltin_onDragOut) == nameArg));
}

// FUNCTION: 0x00965B60
void GASMovieClipObject::TrackMemberButtonHandler(GASStringContext *scArg, const GASString &nameArg, bool deleteFlagArg)
{

    if (nameArg.GetSize() > 2 && nameArg[0] == 'o' && nameArg[1] == 'n')
    {
        GASValue valVar;

        if (GetMemberRaw(scArg, nameArg, &valVar))
        {

            if (!deleteFlagArg)
                return;
        }
        else
        {

            if (deleteFlagArg)
                return;
        }

        if (IsButtonEventName(scArg, nameArg))
        {
            if (deleteFlagArg)
                DynButtonHandlerCount--;
            else
                DynButtonHandlerCount++;
        }
    }
}

// FUNCTION: 0x00965BF0
bool GASMovieClipObject::DeleteMember(GASStringContext *scArg, const GASString &nameArg)
{
    TrackMemberButtonHandler(scArg, nameArg, 1);
    return GASObject::DeleteMember(scArg, nameArg);
}

// MovieClip() called as a function: answers the clip itself, else undefined.
// FUNCTION: 0x00965C20
void GASMovieClipProto::GlobalCtor(const GASFnCall &fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == GASObjectInterface::Object_MovieClipObject)
        fnArg.Result->SetAsObject(static_cast<GASObject *>(fnArg.ThisPtr));
    else
        fnArg.Result->SetUndefined();
}

// FUNCTION: 0x00965C70 GFxLogBase<GASEnvironment>::`scalar deleting destructor'

// rendererString: keeps the string and points the renderer data at it.
// FUNCTION: 0x00965C90
void GFxSprite::SetRendererString(GASString str)
{
    if (!pUserDataHolder)
        pUserDataHolder = new UserDataHolder(ASEnvironment.GetSC());
    pUserDataHolder->UserDataString = str;
    pUserDataHolder->RenUserData.Flags |= GRenderer::UserData::Data_String;
    pUserDataHolder->RenUserData.pString = pUserDataHolder->UserDataString.ToCStr();
}

// FUNCTION: 0x00965D10
GFxFontManager *GFxSprite::GetFontManager() const
{
    if (pRootNode)
        return pRootNode->pFontManager;
    return GetParent()->GetFontManager();
}

// FUNCTION: 0x00965D30
UInt GFxSprite::GetLoadingFrame() const
{
    return (pRootNode && !pRootNode->ImportFlag) ? pRootNode->LoadingFrame : GetFrameCount();
}

// FUNCTION: 0x00965D60
void GFxSprite::IncrementFrameAndCheckForLoop()
{
    CurrentFrame++;

    UInt loadingFrameVar = GetLoadingFrame();
    UInt frameCountVar = pDef->GetFrameCount();

    if ((loadingFrameVar < frameCountVar) && (CurrentFrame >= loadingFrameVar))
    {

        CurrentFrame = (loadingFrameVar > 0) ? loadingFrameVar - 1 : 0;
    }
    else if (CurrentFrame >= frameCountVar)
    {

        CurrentFrame = 0;
        SetHasLoopedPriv(true);
        if (frameCountVar > 1)
        {
            DisplayList.MarkAllEntriesForRemoval();
            SetDirtyFlag();
        }
    }
}

// FUNCTION: 0x00965E70
void GFxSprite::ExecuteImportedInitActions(GFxMovieDef *sourceMovieArg)
{
    GASSERT(sourceMovieArg);

    GFxMovieDefImpl *defImplVar = static_cast<GFxMovieDefImpl *>(sourceMovieArg);
    GFxMovieDataDef *dataDefVar = defImplVar->GetDataDef();

    for (UPInt fVar = 0, fcVar = dataDefVar->GetInitActionListSize(); fVar < fcVar; ++fVar)
    {
        Frame actionsListVar;
        if (dataDefVar->GetInitActions(&actionsListVar, (int)fVar))
        {
            for (UInt iVar = 0; iVar < actionsListVar.GetTagCount(); ++iVar)
            {
                GASExecuteTag *eVar = actionsListVar.GetTag(iVar);

                if (eVar->IsInitImportActionsTag())
                    static_cast<GFxInitImportActions *>(eVar)->ExecuteInContext(this, defImplVar);
                else
                    eVar->ExecuteWithPriority(this, GFxMovieRoot::AP_Highest);
            }
        }
    }
    SetDirtyFlag();
}

// FUNCTION: 0x00965F20
void GFxSprite::ExecuteFrameTagsReverse(UInt frameArg)
{

    GPtr<GFxSprite> thisPtrVar(this);

    GASSERT(frameArg != UInt(~0));
    GASSERT(frameArg < GetLoadingFrame());

    const Frame laylistVar = pDef->GetPlaylist(frameArg);

    for (int iVar = (int)laylistVar.GetTagCount() - 1; iVar >= 0; iVar--)
    {
        GASExecuteTag *eVar = laylistVar.GetTag(iVar);
        eVar->ExecuteStateReverse(this, frameArg);
    }
    SetDirtyFlag();
}

// FUNCTION: 0x00965F90
GFxPlaceObject2 *GFxSprite::FindPreviousPlaceObject2(UInt *frameArg, int depthArg, GFxResourceId idArg)
{
    GASExecuteTag::DepthResId depthIdVar(idArg, depthArg);

    int fVar;
    for (fVar = *frameArg - 1; fVar >= 0; fVar--)
    {
        const Frame laylistVar = pDef->GetPlaylist(fVar);
        for (int iVar = laylistVar.GetTagCount() - 1; iVar >= 0; iVar--)
        {
            GASExecuteTag *eVar = laylistVar.GetTag(iVar);
            if (eVar->GetPlaceObject2_DepthId() == depthIdVar)
            {

                *frameArg = (UInt)fVar;
                return static_cast<GFxPlaceObject2 *>(eVar);
            }
        }
    }

    *frameArg = (UInt)fVar;
    return NULL;
}

// FUNCTION: 0x00966020
void GFxSprite::PropagateMouseEvent(const GFxEventId &idArg)
{
    GPtr<GFxSprite> self(this);
    if (!GetVisible())
        return;

    DisplayList.PropagateMouseEvent(idArg);
    OnEvent(idArg);
}

// FUNCTION: 0x00966080 GFxSprite::PropagateKeyEvent

void GFxSprite::PropagateKeyEvent(const GFxEventId &event, int *keyMask)
{
    GPtr<GFxSprite> keepAlive(this);
    if (!GetVisible())
        return;

    DisplayList.PropagateKeyEvent(event, keyMask);
    OnKeyEvent(event, keyMask);
}

// FUNCTION: 0x009660E0
void GFx_InitializeClassInstance(const GASFnCall &fnArg)
{
    GPtr<GFxSprite> scriptChVar = fnArg.ThisPtr->ToSprite();
    GASSERT(scriptChVar);

    GASFunctionRef ctorFuncVar = fnArg.Arg(0).ToFunction(fnArg.Env);
    GASSERT(!ctorFuncVar.IsNull());

    scriptChVar->SetProtoToPrototypeOf(ctorFuncVar.GetObjectPtr());
}

// FUNCTION: 0x00966150 `GFx_InitObjectMembers'::`2'::InitVisitor::InitVisitor

// FUNCTION: 0x00966170 GFxCharPosInfo::GFxCharPosInfo

void GFx_FindClassAndInitializeClassInstance(const GASFnCall &fnArg);

void GFx_InitObjectMembers(const GASFnCall &fnArg);

// FUNCTION: 0x0096D730
GFxCharacter *GFxSprite::AddDisplayObject(const GFxCharPosInfo &osArg, const GASString &nameArg,
                                          const GTL::garray<GFxSwfEvent *> &eventHandlersArg,
                                          const GASObjectInterface *initSourceArg, bool replaceIfDepthIsOccupiedArg,
                                          UInt createFrameArg, bool laceObjectArg,
                                          GFxCharacterCreateInfo *charCreateOverrideArg, GFxASCharacter *origCharArg)
{
    GFxCharacterCreateInfo ccinfoVar =
        charCreateOverrideArg ? *charCreateOverrideArg : pDefImpl->GetCharacterCreateInfo(osArg.CharacterId);
    if (!ccinfoVar.pCharDef)
    {
        LogError("GFxSprite::AddDisplayObject(): unknown cid = %d\n", osArg.CharacterId.GetIdIndex());
        return NULL;
    }

    GFxCharacter *existingCharVar = DisplayList.GetCharacterAtDepth(osArg.Depth);

    if (laceObjectArg)
    {
        if (existingCharVar && !existingCharVar->GetAcceptAnimMoves())
            return NULL;

        if (existingCharVar && (existingCharVar->GetId() == osArg.CharacterId) &&
            ((nameArg.IsEmpty() && existingCharVar->GetName().IsEmpty()) ||
             (nameArg.IsEmpty() && existingCharVar->IsASCharacter() &&
              static_cast<GFxASCharacter *>(existingCharVar)->HasInstanceBasedName()) ||
             (!nameArg.IsEmpty() && existingCharVar->GetName() == nameArg)))
        {
            if (existingCharVar->GetCreateFrame() == CurrentFrame)
            {
                if (!osArg.HasCxform && !existingCharVar->GetCxform().IsIdentity())
                {
                    GFxCharPosInfo newPosVar = osArg;
                    newPosVar.HasCxform = true;
                    newPosVar.ColorTransform.SetIdentity();
                    MoveDisplayObject(newPosVar);
                }
                else
                    MoveDisplayObject(osArg);
                return NULL;
            }

            replaceIfDepthIsOccupiedArg = 1;
        }
    }
    else
    {
        replaceIfDepthIsOccupiedArg = 1;
    }
    SetDirtyFlag();

    GPtr<GFxCharacter> chVar =
        *ccinfoVar.pCharDef->CreateCharacterInstance(this, osArg.CharacterId, ccinfoVar.pBindDefImpl);
    GFxASCharacter *scriptChVar = chVar->ToASCharacter();
    GFxSprite *spriteChVar = scriptChVar ? scriptChVar->ToSprite() : 0;
    bool nameSetVar = 0;

    chVar->SetScale9GridExists(false);

    const GFxASCharacter *arentVar = chVar->GetParent();
    while (arentVar)
    {
        if (arentVar->GetScale9Grid())
        {
            chVar->SetScale9GridExists(true);
            chVar->PropagateScale9GridExists();
            break;
        }
        arentVar = arentVar->GetParent();
    }

    if (scriptChVar)
    {
        if (!nameArg.IsEmpty())
        {
            chVar->SetName(nameArg);
            nameSetVar = 1;
        }

        if (origCharArg)
        {
            scriptChVar->CloneInternalData(origCharArg);
        }
    }

    chVar->SetCreateFrame((createFrameArg == GFC_MAX_UINT) ? CurrentFrame : createFrameArg);

    bool needConstructVar = true;
    GFxMovieRoot *rootVar = GetMovieRoot();
    if (scriptChVar)
    {
        for (UPInt iVar = 0, nVar = eventHandlersArg.size(); iVar < nVar; iVar++)
        {
            eventHandlersArg[iVar]->AttachTo(scriptChVar);

            if (spriteChVar && eventHandlersArg[iVar]->Event.IsButtonEvent())
                spriteChVar->SetHasButtonHandlers(true);

            if (laceObjectArg)
            {
                if (eventHandlersArg[iVar]->Event.Id == GFxEventId::Event_Initialize)
                {
                    GASActionBufferData *actionOpDataVar = eventHandlersArg[iVar]->pActionOpData;
                    if (actionOpDataVar && !actionOpDataVar->IsNull())
                    {
                        GFxMovieRoot::ActionEntry *peVar = rootVar->InsertEmptyAction(GFxMovieRoot::AP_Initialize);
                        if (peVar)
                        {
                            GPtr<GASActionBuffer> buffVar =
                                *new GASActionBuffer(scriptChVar->GetASEnvironment()->GetSC(), actionOpDataVar);
                            peVar->SetAction(scriptChVar, buffVar);
                        }
                    }
                }
            }
        }
    }

    UInt sessionIdVar = 0;
    if (scriptChVar)
    {
        GASGlobalContext *gctxtVar = this->GetGC();

        GASFunctionRef ctorFuncVar;
        const GFxString *symbolNameVar =
            chVar->GetResourceMovieDef()->GetNameOfExportedResource(ccinfoVar.pCharDef->GetId());

        UInt oldSessionIdVar;
        sessionIdVar = rootVar->ActionQueue.StartNewSession(&oldSessionIdVar);

        if (symbolNameVar)
        {
            GASString symbolNamePtrVar = GetASEnvironment()->CreateString(*symbolNameVar);

            if (gctxtVar->FindRegisteredClass(GetASEnvironment()->GetSC(), symbolNamePtrVar, &ctorFuncVar))
            {
                GFxMovieRoot::ActionEntry *peVar = rootVar->InsertEmptyAction(GFxMovieRoot::AP_Initialize);
                GASValueArray aramsVar;
                aramsVar.push_back(ctorFuncVar);
                if (peVar)
                    peVar->SetAction(scriptChVar, GFx_InitializeClassInstance, &aramsVar);

                {
                    GFxMovieRoot::ActionEntry *peVar = rootVar->InsertEmptyAction(GFxMovieRoot::AP_Construct);
                    if (peVar)
                        peVar->SetAction(scriptChVar, GFxEventId::Event_Construct);
                    needConstructVar = false;
                }

                if (GetVersion() >= 6 && initSourceArg && scriptChVar)
                {
                    aramsVar.resize(0);
                    GASValue vVar;
                    vVar.SetAsObjectInterface(const_cast<GASObjectInterface *>(initSourceArg));
                    aramsVar.push_back(vVar);
                    GFxMovieRoot::ActionEntry *peVar = rootVar->InsertEmptyAction(GFxMovieRoot::AP_Construct);
                    if (peVar)
                        peVar->SetAction(scriptChVar, GFx_InitObjectMembers, &aramsVar);
                }

                peVar = rootVar->InsertEmptyAction(GFxMovieRoot::AP_Construct);
                if (peVar)
                    peVar->SetAction(scriptChVar, ctorFuncVar);
            }
            else if (laceObjectArg)
            {
                GASValueArray aramsVar;
                aramsVar.push_back(GASValue(symbolNamePtrVar));

                GFxMovieRoot::ActionEntry *peVar = rootVar->InsertEmptyAction(GFxMovieRoot::AP_Construct);
                if (peVar)
                    peVar->SetAction(scriptChVar, GFx_FindClassAndInitializeClassInstance, &aramsVar);
                needConstructVar = false;
            }
            else
            {
                if (GetVersion() >= 6 && initSourceArg && scriptChVar)
                {
                    GASValueArray aramsVar;
                    GASValue vVar;
                    vVar.SetAsObjectInterface(const_cast<GASObjectInterface *>(initSourceArg));
                    aramsVar.push_back(vVar);
                    GFxMovieRoot::ActionEntry *peVar = rootVar->InsertEmptyAction(GFxMovieRoot::AP_Construct);
                    if (peVar)
                        peVar->SetAction(scriptChVar, GFx_InitObjectMembers, &aramsVar);
                }
            }
        }
        if (laceObjectArg && needConstructVar)
        {
            GFxMovieRoot::ActionEntry *peVar = rootVar->InsertEmptyAction(GFxMovieRoot::AP_Construct);
            if (peVar)
                peVar->SetAction(scriptChVar, GFxEventId::Event_Construct);
        }
        rootVar->ActionQueue.RestoreSession(oldSessionIdVar);
    }

    DisplayList.AddDisplayObject(osArg, chVar.GetPtr(), replaceIfDepthIsOccupiedArg);

    if (nameSetVar)
        rootVar->ResolveStickyVariables(scriptChVar);

    if (scriptChVar)
    {
        if (!laceObjectArg)
            rootVar->DoActionsForSession(sessionIdVar);

        if (nameSetVar && nameArg == ASEnvironment.GetBuiltin(GASBuiltin_hitArea))
            SetHitArea(scriptChVar);
    }

    return chVar.GetPtr();
}

// FUNCTION: 0x00966200
GFxCharacter *GFxSprite::GetCharacterAtDepth(int depthArg)
{
    int indexVar = DisplayList.GetDisplayIndex(depthArg);
    if (indexVar == -1)
        return 0;
    return DisplayList.GetDisplayObject(indexVar).pCharacter.GetPtr();
}

// FUNCTION: 0x00966230
bool GFxSprite::ReplaceChildCharacter(GFxASCharacter *oldCharArg, GFxASCharacter *newCharArg)
{
    GASSERT(oldCharArg != 0);
    GASSERT(newCharArg != 0);
    GASSERT(oldCharArg->GetParent() == this);

    SInt indexVar = DisplayList.GetDisplayIndex(oldCharArg->GetDepth());
    if (indexVar == -1)
        return 0;
    GFxDisplayList::DisplayEntry &eVar = DisplayList.GetDisplayObject(indexVar);

    oldCharArg->OnEventUnload();
    GetMovieRoot()->DoActions();

    newCharArg->CopyPhysicalProperties(oldCharArg);

    if (newCharArg->IsSprite() && oldCharArg->IsSprite())
    {
        newCharArg->ToSprite()->SetLockRoot(oldCharArg->ToSprite()->IsLockRoot());
    }

    eVar.SetCharacter(newCharArg);
    SetDirtyFlag();
    return true;
}

// Built-in properties first, then the clip object (or, before it exists, the
// prototype), then child characters by name, then _global.
// FUNCTION: 0x00966320
bool GFxSprite::GetMember(GASEnvironment *penv, GASStringContext *psc, const GASString &name, GASValue *pval)
{
    if (IsStandardMember(name))
    {
        StandardMember member = GetStandardMemberConstant(name);
        if (GetStandardMember(member, pval, 0))
            return true;

        switch (member)
        {
        case M_transform: {
            GPtr<GASTransformObject> transform = *new GASTransformObject(GetASEnvironment(), this);
            pval->SetAsObject(transform);
            return true;
        }
        case M_version:
            if (Level >= 0)
            {
                pval->SetString(GetASEnvironment()->CreateConstString(GFX_FLASH_VERSION));
                return true;
            }
            break;
        }
    }

    if (ASMovieClipObj)
    {
        if (penv && ASMovieClipObj->GetMember(penv, name, pval))
            return true;
        if (psc && ASMovieClipObj->GetMemberRaw(psc, name, pval))
            return true;
    }
    else
    {
        GASObject *proto = pProto;
        if (proto && penv && proto->GetMember(penv, name, pval))
            return true;
        if (proto && psc && proto->GetMemberRaw(psc, name, pval))
            return true;
    }

    GFxASCharacter *child = DisplayList.GetCharacterByName(ASEnvironment.GetSC(), name);
    if (child)
    {
        pval->SetAsCharacter(child);
        return true;
    }

    if (ASEnvironment.GetBuiltin(GASBuiltin__global).CompareBuiltIn_CaseCheck(name, ASEnvironment.IsCaseSensitive()))
    {
        pval->SetAsObject(ASEnvironment.GetGC()->pGlobal);
        return true;
    }
    return false;
}

// FUNCTION: 0x00966510
bool GFxSprite::ExecuteEvent(const GFxEventId &idArg)
{

    GPtr<GFxSprite> thisPtrVar(this);

    if (GFxASCharacter::ExecuteEvent(idArg))
    {

        if (idArg == GFxEventId::Event_Unload)
            SetUnloaded(true);
        return true;
    }
    return false;
}

// FUNCTION: 0x00966570
bool GFxSprite::InvokeArgs(const char *methodNameArg, GASValue *resultArg, const char *methodArgFmtArg, va_list argsArg)
{

    GPtr<GFxSprite> thisPtrVar(this);

    return GAS_InvokeParsed(methodNameArg, resultArg, this, &ASEnvironment, methodArgFmtArg, argsArg);
}

// FUNCTION: 0x009665D0
void GFxSprite::SetMask(GFxSprite *maskSpriteArg)
{
    GFxSprite *oldMaskVar = GetMask();
    if (oldMaskVar)
    {

        oldMaskVar->SetMaskOwner(NULL);
    }

    GFxSprite *oldOwnerVar = GetMaskOwner();
    if (oldOwnerVar)
    {
        oldOwnerVar->SetMask(NULL);
    }

    if (pMaskCharacter && !IsUsedAsMask())
        pMaskCharacter->Release();
    pMaskCharacter = maskSpriteArg;
    SetUsedAsMask(false);
    if (pMaskCharacter)
        pMaskCharacter->AddRef();

    if (maskSpriteArg)
    {

        SetClipDepth(0);

        GFxSprite *oldOwnerVar = maskSpriteArg->GetMaskOwner();
        if (oldOwnerVar)
        {
            oldOwnerVar->SetMask(NULL);
        }

        maskSpriteArg->SetMaskOwner(this);
    }
    SetDirtyFlag();
}

// FUNCTION: 0x00965490
void GFxSprite::SetMaskOwner(GFxSprite *maskOwnerArg)
{
    if (GetMask())
        SetMask(NULL);

    SetUsedAsMask((maskOwnerArg != NULL) ? true : false);
    pMaskOwner = maskOwnerArg;
}

// FUNCTION: 0x00966680
void GFxSprite::PropagateScale9GridExists()
{
    bool actualGridVar = GetScale9Grid() != 0;

    if (!DoesScale9GridExist() && actualGridVar)
        return;

    for (int iVar = 0; iVar < DisplayList.GetCharacterCount(); ++iVar)
    {
        GFxCharacter *chVar = DisplayList.GetCharacter(iVar);
        chVar->SetScale9GridExists(DoesScale9GridExist() || actualGridVar);
        chVar->PropagateScale9GridExists();
    }
}

// FUNCTION: 0x009666F0
void GFx_SpriteNextFrame(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    int availableFrameCountVar = spriteVar->GetLoadingFrame();
    int currentFrameVar = spriteVar->GetCurrentFrame();
    if (currentFrameVar < availableFrameCountVar)
        spriteVar->GotoFrame(currentFrameVar + 1);
    spriteVar->SetPlayState(GFxMovie::Stopped);
}

// FUNCTION: 0x00966740
void GFx_SpriteGetBytesTotal(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;
    fnArg.Result->SetInt(spriteVar->GetResourceMovieDef()->GetFileBytes());
}

// FUNCTION: 0x00966780
void GFx_SpriteDuplicateMovieClip(const GASFnCall &fnArg)
{
    fnArg.Result->SetUndefined();
    GPtr<GFxSprite> spriteVar = GFx_SpriteGetTarget(fnArg);
    if (!spriteVar || fnArg.NArgs < 2)
        return;

    GPtr<GFxASCharacter> newChVar = spriteVar->CloneDisplayObject(
        fnArg.Arg(0).ToString(fnArg.Env), ((SInt)fnArg.Arg(1).ToNumber(fnArg.Env)) + 16384,
        (fnArg.NArgs == 3) ? fnArg.Arg(2).ToObjectInterface(fnArg.Env) : 0);

    if (spriteVar->GetVersion() >= 6)
    {
        fnArg.Result->SetAsCharacter(newChVar.GetPtr());
    }
}

// FUNCTION: 0x00966890
void GFx_SpriteSetMask(const GASFnCall &fnArg)
{
    fnArg.Result->SetUndefined();

    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    if (fnArg.NArgs >= 1)
    {
        if (fnArg.Arg(0).IsNull())
        {

            spriteVar->SetMask(NULL);
        }
        else
        {
            GFxASCharacter *objVar = fnArg.Arg(0).ToASCharacter(fnArg.Env);
            if (objVar)
            {
                GFxSprite *maskSprVar = objVar->ToSprite();
                spriteVar->SetMask(maskSprVar);
            }
            else
                spriteVar->SetMask(NULL);
        }
    }
}

// FUNCTION: 0x00966900
void GFx_SpriteGetNextHighestDepth(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    SInt depthVar = GTL::gmax<SInt>(0, spriteVar->GetLargestDepthInUse() - 16384 + 1);
    fnArg.Result->SetInt(depthVar);
}

// FUNCTION: 0x00966950
void GFx_SpriteGetInstanceAtDepth(const GASFnCall &fnArg)
{
    fnArg.Result->SetUndefined();
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    if (fnArg.NArgs >= 1)
    {
        GFxCharacter *charVar = spriteVar->GetCharacterAtDepth(((int)fnArg.Arg(0).ToNumber(fnArg.Env)) + 16384);
        if (charVar)
            fnArg.Result->SetAsCharacter(charVar->ToASCharacter());
    }
}

// FUNCTION: 0x009669C0
void GFxSprite::Clear()
{
    if (pDrawingAPI)
    {
        pDrawingAPI->Clear();
    }
    InvalidatePointTestCache();
    SetDirtyFlag();
}

// FUNCTION: 0x009669F0
void GFxSprite::LineTo(Float xArg, Float yArg)
{
    if (!pDrawingAPI)
        pDrawingAPI = *new GFxDrawingContext;
    pDrawingAPI->LineTo(PixelsToTwips(xArg), PixelsToTwips(yArg));
    InvalidatePointTestCache();
}

// FUNCTION: 0x00966A80
void GFxSprite::CurveTo(Float cxArg, Float cyArg, Float axArg, Float ayArg)
{
    if (!pDrawingAPI)
        pDrawingAPI = *new GFxDrawingContext;
    pDrawingAPI->CurveTo(PixelsToTwips(cxArg), PixelsToTwips(cyArg), PixelsToTwips(axArg), PixelsToTwips(ayArg));
    InvalidatePointTestCache();
}

// Resolves the sprite serving as this instance's hit area.
// Stores the flag and passes it to every character of the display list.
// FUNCTION: 0x00966BA0
void GFxSprite::SetStateChangeFlags(UInt8 flags)
{
    int n = DisplayList.GetCharacterCount();
    StateChangeFlags = flags;
    for (int i = 0; i < n; i++)
        DisplayList.GetCharacter(i)->SetStateChangeFlags(flags);
}

// FUNCTION: 0x00966BF0
GFxSprite *GFxSprite::GetHitArea()
{
    if (pHitArea)
    {
        GFxASCharacter *character = pHitArea->ResolveCharacter(pRoot);
        if (character)
            return character->ToSprite();
    }
    return 0;
}

// This sprite's place in the movie's list of sprites with a hit area, or -1.
// FUNCTION: 0x00966C20
SPInt GFxSprite::GetHitAreaIndex() const
{
    UPInt count = pRoot->SpritesWithHitArea.size();
    if (pHitArea)
    {
        for (UPInt i = 0; i < count; ++i)
            if (pRoot->SpritesWithHitArea[i] == this)
                return SPInt(i);
    }
    return -1;
}

// FUNCTION: 0x00966C60
void GFx_SpriteClear(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;
    spriteVar->Clear();
}

// FUNCTION: 0x00966C80
void GFx_SpriteLineTo(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    if (fnArg.NArgs >= 2)
    {
        Float xVar = (Float)(fnArg.Arg(0).ToNumber(fnArg.Env));
        Float yVar = (Float)(fnArg.Arg(1).ToNumber(fnArg.Env));
        spriteVar->LineTo(xVar, yVar);
    }
}

// FUNCTION: 0x00966CF0
void GFx_SpriteCurveTo(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    if (fnArg.NArgs >= 4)
    {
        Float cxVar = (Float)(fnArg.Arg(0).ToNumber(fnArg.Env));
        Float cyVar = (Float)(fnArg.Arg(1).ToNumber(fnArg.Env));
        Float axVar = (Float)(fnArg.Arg(2).ToNumber(fnArg.Env));
        Float ayVar = (Float)(fnArg.Arg(3).ToNumber(fnArg.Env));
        spriteVar->CurveTo(cxVar, cyVar, axVar, ayVar);
    }
}

// FUNCTION: 0x00966E50 GFxLogBase<GFxCharacter>::LogError

// FUNCTION: 0x00966E90 GFxLogBase<GFxCharacter>::LogWarning

// FUNCTION: 0x00966ED0 GFxLogBase<GFxCharacter>::LogScriptError

// FUNCTION: 0x00966F30 GASMovieClipObject::GetSprite

// Runs the tags of one frame: state-only (no actions) when seeking, skipping
// the remove tags when asked.
// FUNCTION: 0x00966FA0 GFxMovieRoot::IsKeyboardFocused

// FUNCTION: 0x00967090
void GFxSprite::AddActionBuffer(GASActionBuffer *aArg, GFxActionPriority::Priority rioArg)
{
    GFxMovieRoot::ActionEntry *peVar = pRoot->InsertEmptyAction(rioArg);
    if (peVar)
        peVar->SetAction(this, aArg);
}

// FUNCTION: 0x00967120
GFxPlaceObject2 *GFxSprite::FindPreviousPlaceObjectInfo(GFxCharPosInfo *posArg, UInt *frameArg, int depthArg,
                                                        GFxResourceId idArg, UInt findPrevFlagsArg)
{
    GFxPlaceObject2 *tagVar;
    GFxPlaceObject2 *prevTagVar;
    UInt currentFrameVar = *frameArg;

    tagVar = FindPreviousPlaceObject2(&currentFrameVar, depthArg, idArg);
    if (!tagVar)
        return 0;

    if (!(findPrevFlagsArg & FindPrev_AllowMove))
    {

        while (tagVar->PlaceType == GFxPlaceObject2::Place_Move)
        {

            if (!posArg->HasMatrix && tagVar->Pos.HasMatrix)
            {
                posArg->HasMatrix = 1;
                posArg->Matrix_1 = tagVar->Pos.Matrix_1;
            }
            if (!posArg->HasCxform && tagVar->Pos.HasCxform)
            {
                posArg->HasCxform = 1;
                posArg->ColorTransform = tagVar->Pos.ColorTransform;
            }
            if (!posArg->BlendMode && tagVar->Pos.BlendMode)
            {
                posArg->BlendMode = tagVar->Pos.BlendMode;
            }
            if (!posArg->TextFilter && tagVar->Pos.TextFilter)
            {
                posArg->TextFilter = tagVar->Pos.TextFilter;
            }

            tagVar = FindPreviousPlaceObject2(&currentFrameVar, depthArg, idArg);
            if (!tagVar)
                return 0;
        }
    }

    *frameArg = currentFrameVar;

    posArg->CharacterId = tagVar->Pos.CharacterId;
    posArg->ClipDepth = tagVar->Pos.ClipDepth;
    posArg->Depth = tagVar->Pos.Depth;
    posArg->Ratio = tagVar->Pos.Ratio;

    if (!posArg->HasCxform)
    {
        posArg->HasCxform = tagVar->Pos.HasCxform;
        posArg->ColorTransform = tagVar->Pos.ColorTransform;
    }
    if (!posArg->HasMatrix)
    {
        posArg->HasMatrix = tagVar->Pos.HasMatrix;
        posArg->Matrix_1 = tagVar->Pos.Matrix_1;
    }
    if (!posArg->BlendMode)
    {
        posArg->BlendMode = tagVar->Pos.BlendMode;
    }
    if (!posArg->TextFilter)
    {
        posArg->TextFilter = tagVar->Pos.TextFilter;
    }

    if (tagVar->PlaceType == GFxPlaceObject2::Place_Move)
    {
        if ((posArg->HasCxform || !(findPrevFlagsArg & FindPrev_NeedCXForm)) &&
            (posArg->HasMatrix || !(findPrevFlagsArg & FindPrev_NeedMatrix)) &&
            (posArg->BlendMode || !(findPrevFlagsArg & FindPrev_NeedBlend)) &&
            (posArg->TextFilter || !(findPrevFlagsArg & FindPrev_NeedFilters)))
        {
            return tagVar;
        }
    }

    prevTagVar = tagVar;
    while ((prevTagVar->PlaceType != GFxPlaceObject2::Place_Add) &&
           (!posArg->HasMatrix || !posArg->HasCxform || !posArg->BlendMode || !posArg->TextFilter))
    {
        prevTagVar = FindPreviousPlaceObject2(&currentFrameVar, depthArg, idArg);
        if (!prevTagVar)
            break;

        if (!posArg->HasCxform && prevTagVar->Pos.HasCxform)
        {
            posArg->ColorTransform = prevTagVar->Pos.ColorTransform;
            posArg->HasCxform = 1;
        }
        if (!posArg->HasMatrix && prevTagVar->Pos.HasMatrix)
        {
            posArg->Matrix_1 = prevTagVar->Pos.Matrix_1;
            posArg->HasMatrix = 1;
        }
        if (!posArg->BlendMode && prevTagVar->Pos.BlendMode)
        {
            posArg->BlendMode = prevTagVar->Pos.BlendMode;
        }
        if (!posArg->TextFilter && prevTagVar->Pos.TextFilter)
        {
            posArg->TextFilter = prevTagVar->Pos.TextFilter;
        }
    }

    if (findPrevFlagsArg & FindPrev_NeedCXForm)
        posArg->HasCxform = 1;
    if (findPrevFlagsArg & FindPrev_NeedMatrix)
        posArg->HasMatrix = 1;
    if ((findPrevFlagsArg & FindPrev_NeedBlend) && !posArg->BlendMode)
        posArg->BlendMode = GRenderer::Blend_Normal;

    return tagVar;
}

// FUNCTION: 0x00967460
void GFxSprite::GotoFrame(UInt targetFrameNumberArg)
{

    targetFrameNumberArg = (UInt)GTL::gclamp<SInt>(targetFrameNumberArg, 0, (SInt)GetLoadingFrame() - 1);

    if (targetFrameNumberArg < CurrentFrame)
    {
        for (UInt fVar = CurrentFrame; fVar > targetFrameNumberArg; fVar--)
        {
            ExecuteFrameTagsReverse(fVar);
        }

        CurrentFrame = targetFrameNumberArg;

        ExecuteFrameTags(targetFrameNumberArg, false, true);
        GetMovieRoot()->ActionQueue.FlushOnLoadQueues();
        DisplayList.RemoveMarkedObjects();
    }
    else if (targetFrameNumberArg > CurrentFrame)
    {
        for (UInt fVar = CurrentFrame + 1; fVar < targetFrameNumberArg; fVar++)
        {

            ExecuteFrameTags(fVar, true);
        }

        CurrentFrame = targetFrameNumberArg;
        ExecuteFrameTags(targetFrameNumberArg, false);
        GetMovieRoot()->ActionQueue.FlushOnLoadQueues();
        DisplayList.RemoveMarkedObjects();
    }

    PlayStatePriv = GFxMovie::Stopped;
}

// FUNCTION: 0x00967510
bool GFxSprite::GotoLabeledFrame(const char *labelArg, SInt offsetArg)
{
    UInt targetFrameVar = GFC_MAX_UINT;
    if (pDef->GetLabeledFrame(labelArg, &targetFrameVar, 0))
    {
        const UInt frame = targetFrameVar;
        GotoFrame(frame + offsetArg);
        return true;
    }
    else
    {
        LogWarning("Error: MovieImpl::GotoLabeledFrame('%s') unknown label\n", labelArg);
        return false;
    }
}

// FUNCTION: 0x00967580
void GFxSprite::Display(GFxDisplayContext &contextArg)
{

    if (!IsDisplayable())
        return;

    GFxResourceBinding *saveVar = contextArg.pResourceBinding;
    contextArg.pResourceBinding = &pDefImpl->GetResourceBinding();

    GFxSprite *maskVar = GetMask();
    bool maskedVar = false;
    if (maskVar)
    {
        if (!maskVar->IsUsedAsMask() || maskVar->IsUnloaded())
        {

            SetMask(NULL);
        }
        else
        {
            contextArg.PushAndDrawMask(maskVar);
            maskedVar = true;
        }
    }

    if (pDrawingAPI)
    {

        Matrix worldVar;
        GetWorldMatrix(&worldVar);
        Cxform colorVar;
        GetWorldCxform(&colorVar);
        GRenderer::BlendType blendVar = GetActiveBlendMode();
        pDrawingAPI->Display(contextArg, worldVar, colorVar, blendVar, GetClipDepth() > 0);
    }

    if (!pUserDataHolder)
        DisplayList.Display(contextArg);
    else
    {
        contextArg.GetRenderer()->PushUserData(&pUserDataHolder->RenUserData);
        DisplayList.Display(contextArg);
        contextArg.GetRenderer()->PopUserData();
    }

    contextArg.pResourceBinding = saveVar;

    DoDisplayCallback();

    if (maskedVar)
    {
        contextArg.PopMask();
    }
}

// FUNCTION: 0x009676C0
void GFx_InitObjectMembers(const GASFnCall &fnArg)
{
    GASSERT(fnArg.Env);
    GASSERT(fnArg.NArgs == 1);

    GPtr<GFxSprite> scriptChVar = fnArg.ThisPtr->ToSprite();
    GASSERT(scriptChVar);

    const GASObjectInterface *initSourceVar = fnArg.Arg(0).ToObjectInterface(fnArg.Env);

    struct InitVisitor : public GASObject::MemberVisitor
    {
        GASEnvironment *pEnv;
        GFxASCharacter *pCharacter;

        InitVisitor(GASEnvironment *envArg, GFxASCharacter *charArg) : pEnv(envArg), pCharacter(charArg)
        {
        }

        virtual void Visit(const GASString &nameArg, const GASValue &valArg, UByte flagsArg)
        {
            GUNUSED(flagsArg);
            pCharacter->SetMember(pEnv, nameArg, valArg);
        }
    };
    InitVisitor memberVisitorVar(fnArg.Env, scriptChVar);
    initSourceVar->VisitMembers(memberVisitorVar.pEnv->GetSC(), &memberVisitorVar);
}

// FUNCTION: 0x00967740
void GFxSprite::ReplaceDisplayObject(const GFxCharPosInfo &osArg, const GASString &nameArg)
{
    GASSERT(pDef);

    GFxCharacterCreateInfo ccinfoVar = pDefImpl->GetCharacterCreateInfo(osArg.CharacterId);
    if (ccinfoVar.pCharDef == NULL)
    {
        LogError("Sprite::ReplaceDisplayObject(): unknown cid = %d\n", osArg.CharacterId.GetIdIndex());
        return;
    }
    GASSERT(ccinfoVar.pCharDef && ccinfoVar.pBindDefImpl);

    GPtr<GFxCharacter> chVar =
        *ccinfoVar.pCharDef->CreateCharacterInstance(this, osArg.CharacterId, ccinfoVar.pBindDefImpl);
    GASSERT(chVar);

    ReplaceDisplayObject(osArg, chVar, nameArg);
}

// FUNCTION: 0x009677D0
bool GFxSprite::GetStandardMember(StandardMember memberArg, GASValue *valArg, bool opcodeFlagArg) const
{
    if (GFxASCharacter::GetStandardMember(memberArg, valArg, opcodeFlagArg))
        return true;

    switch (memberArg)
    {
    case M_currentframe:
        valArg->SetInt(CurrentFrame + 1);
        return true;

    case M_totalframes:
        valArg->SetInt(pDef->GetFrameCount());
        return true;

    case M_framesloaded:
        valArg->SetInt(GetLoadingFrame());
        return true;

    case M_lockroot:
        valArg->SetBool(IsLockRoot());
        return true;

    case M_focusEnabled: {
        if (FocusEnabled.IsDefined())
            valArg->SetBool(FocusEnabled.IsTrue());
        else
            valArg->SetUndefined();
        return 1;
    }

    case M_tabChildren: {
        if (TabChildren.IsDefined())
            valArg->SetBool(TabChildren.IsTrue());
        else
            valArg->SetUndefined();
        return 1;
    }

    case M_hitArea:
        if (pHitArea)
        {
            valArg->SetAsCharacterHandle(pHitArea);
            return true;
        }
        valArg->SetUndefined();
        break;

    case M_scale9Grid:
        if (GetASEnvironment()->GetVersion() >= 8)
        {
            if (pScale9Grid)
            {
                GASEnvironment *envVar = const_cast<GASEnvironment *>(GetASEnvironment());
                GPtr<GASRectangleObject> rectObjVar = *new GASRectangleObject(envVar);
                GASRect grVar(TwipsToPixels(pScale9Grid->x), TwipsToPixels(pScale9Grid->y),
                              TwipsToPixels(pScale9Grid->x + pScale9Grid->w),
                              TwipsToPixels(pScale9Grid->y + pScale9Grid->h));
                rectObjVar->SetProperties(envVar, grVar);
                valArg->SetAsObject(rectObjVar);
            }
            else
            {
                valArg->SetUndefined();
            }
            return true;
        }
        break;

    case M_hitTestDisable:
        if (GetASEnvironment()->CheckExtensions())
        {
            valArg->SetBool(IsHitTestDisableFlagSet());
            return 1;
        }
        break;

    default:
        break;
    }
    return false;
}

// FUNCTION: 0x00967AB0
void GFxSprite::CallFrameActions(UInt frameNumberArg)
{
    if (frameNumberArg == UInt(~0) || frameNumberArg >= GetLoadingFrame())
    {

        LogError("Error: CallFrame('%d') - unknown frame\n", frameNumberArg);
        return;
    }

    UInt aqOldSessionVar, aqCurSessionVar = pRoot->ActionQueue.StartNewSession(&aqOldSessionVar);

    const Frame laylistVar = pDef->GetPlaylist(frameNumberArg);
    for (UInt iVar = 0; iVar < laylistVar.GetTagCount(); iVar++)
    {
        GASExecuteTag *eVar = laylistVar.GetTag(iVar);
        if (eVar->IsActionTag())
        {
            eVar->Execute(this);
        }
    }
    pRoot->ActionQueue.RestoreSession(aqOldSessionVar);

    pRoot->DoActionsForSession(aqCurSessionVar);
}

// FUNCTION: 0x00967B70
bool GFxSprite::OnKeyEvent(const GFxEventId &idArg, int *keyMaskArg)
{
    bool rvVar = false;
    if (idArg.Id == GFxEventId::Event_KeyDown)
    {

        OnEvent(idArg);

        GASSERT(keyMaskArg != 0);

        if (!((*keyMaskArg) & GFxCharacter::KeyMask_KeyPress))
        {
            int kcVar = idArg.ConvertToButtonKeyCode();
            if (kcVar)
            {
                GFxEventId keyPress;
                keyPress.KeyCode = short(kcVar);
                keyPress.Id = GFxEventId::Event_KeyPress;
                keyPress.WcharCode = 0;
                keyPress.AsciiCode = 0;
                keyPress.MouseIndex = 0;
                keyPress.RollOverCnt = 0;
                keyPress.SpecialKeysState.Reset();
                if ((rvVar = OnEvent(keyPress)) != 0)
                    *keyMaskArg |= GFxCharacter::KeyMask_KeyPress;
            }
        }

        if (GetMovieRoot()->IsKeyboardFocused(this) &&
            (idArg.KeyCode == GFxKey::Return || idArg.KeyCode == GFxKey::Space))
        {

            OnEvent(GFxEventId::Event_Press);
            OnEvent(GFxEventId::Event_Release);
        }
        return rvVar;
    }
    else
        return OnEvent(idArg);
}

// FUNCTION: 0x00967C90
bool GFxSprite::OnEvent(const GFxEventId &idArg)
{
    GFxSpriteDef *spriteDefVar = (Flags & 0x40) ? static_cast<GFxSpriteDef *>(pDef.GetPtr()) : 0;
    if (spriteDefVar && (spriteDefVar->GetButtonFrameFlags() & 7))
    {
        UByte frameFlagsVar = spriteDefVar->GetButtonFrameFlags();
        switch (idArg.Id)
        {
        case GFxEventId::Event_ReleaseOutside:
        case GFxEventId::Event_RollOut:
            if (frameFlagsVar & 1)
                GotoLabeledFrame("_up");
            break;
        case GFxEventId::Event_Press:
            if (frameFlagsVar & 2)
                GotoLabeledFrame("_down");
            break;
        case GFxEventId::Event_Release:
        case GFxEventId::Event_RollOver:
        case GFxEventId::Event_DragOut:
            if (frameFlagsVar & 4)
                GotoLabeledFrame("_over");
            break;
        }
    }

    do
    {
        if (HasEventHandler(idArg))
            continue;

        GASStringContext *scVar = GetASEnvironment()->GetSC();
        GASString methodNameVar(idArg.GetFunctionName(scVar));
        if (!methodNameVar.IsEmpty())
        {
            bool hasMethodVar = false;
            GASValue methodVar;

            GASObject *objVar = ASMovieClipObj ? ASMovieClipObj.GetPtr() : Get__proto__();
            if (objVar && objVar->GetMemberRaw(ASEnvironment.GetSC(), methodNameVar, &methodVar))
                hasMethodVar = true;

            if ((idArg.Id != GFxEventId::Event_KeyDown && idArg.Id != GFxEventId::Event_KeyUp) ||
                (ASEnvironment.GetVersion() >= 6 && GetMovieRoot()->IsKeyboardFocused(this)))
            {
                if (hasMethodVar)
                    continue;
            }
        }

        if (idArg.Id == GFxEventId::Event_Unload)
            SetUnloaded(true);
        return false;
    } while (0);

    GFxMovieRoot::ActionEntry *peVar = GetMovieRoot()->InsertEmptyAction();
    if (peVar)
        peVar->SetAction(this, idArg);
    return true;
}

// FUNCTION: 0x00967F10
bool GFxSprite::Invoke(const char *methodNameArg, GASValue *resultArg, UInt numArgsArg)
{

    GPtr<GFxSprite> thisPtrVar(this);

    return GAS_Invoke(methodNameArg, resultArg, this, &ASEnvironment, numArgsArg, ASEnvironment.GetTopIndex());
}

// FUNCTION: 0x00967F80
bool GFxSprite::ActsAsButton() const
{
    if (IsLevelsMovie() || !IsEnabledFlagSet())
        return false;
    // before the clip object exists its prototype decides
    GASMovieClipObject *pobj =
        ASMovieClipObj ? ASMovieClipObj.GetPtr() : static_cast<GASMovieClipObject *>(pProto.GetPtr());
    if (pobj)
        return pobj->ActsAsButton();
    return false;
}

// FUNCTION: 0x00967FC0
bool GFxSprite::IsTabable() const
{
    if (!GetVisible())
        return false;
    if (!IsTabEnabledFlagDefined())
    {
        GASObject *pproto = pProto;
        if (pproto)
        {
            GASValue val;
            if (pproto->GetMemberRaw(ASEnvironment.GetSC(), ASEnvironment.CreateConstString("tabEnabled"), &val))
                return val.ToBool(&ASEnvironment);
        }
        return (ActsAsButton() || GetTabIndex() > 0);
    }
    return IsTabEnabledFlagTrue();
}

// FUNCTION: 0x009680C0
bool GFxSprite::IsFocusEnabled() const
{
    if (!FocusEnabled.IsDefined())
    {
        GASObject *pproto = pProto;
        if (pproto)
        {
            GASValue focusEnabledVal;
            if (pproto->GetMemberRaw(ASEnvironment.GetSC(), ASEnvironment.CreateConstString("focusEnabled"),
                                     &focusEnabledVal))
                return focusEnabledVal.ToBool(&ASEnvironment);
        }
        return ActsAsButton();
    }
    if (FocusEnabled.IsFalse())
        return ActsAsButton();
    return FocusEnabled.IsTrue();
}

// FUNCTION: 0x009681B0
void GFxSprite::OnGettingKeyboardFocus()
{
    if (ActsAsButton() && !GetMovieRoot()->DisableFocusRolloverEvent.IsTrue())
        OnButtonEvent(GFxEventId::Event_RollOver);
}

// FUNCTION: 0x00968210
bool GFxSprite::OnLosingKeyboardFocus(GFxASCharacter *, GFxFocusMovedType)
{
    if (ActsAsButton() && GetMovieRoot()->IsFocusRectShown() && !GetMovieRoot()->DisableFocusRolloverEvent.IsTrue())
    {
        OnButtonEvent(GFxEventId::Event_RollOut);
    }
    return true;
}

// FUNCTION: 0x00968290
UInt GFxSprite::GetCursorType() const
{
    if (ActsAsButton())
    {
        const GASEnvironment *envVar = GetASEnvironment();
        GASValue valVar;

        if (const_cast<GFxSprite *>(this)->GetMemberRaw(envVar->GetSC(), envVar->GetBuiltin(GASBuiltin_useHandCursor),
                                                        &valVar))
        {
            if (!valVar.ToBool(envVar))
                return GFxASCharacter::GetCursorType();
        }
        return GFxMouseCursorEvent::HAND;
    }
    return GFxASCharacter::GetCursorType();
}

// FUNCTION: 0x00968320
void GFx_SpriteGotoAndPlay(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    if (fnArg.NArgs < 1)
    {
        spriteVar->LogScriptError("Error: GFx_SpriteGotoAndPlay needs one arg\n");
        return;
    }

    const GASValue &argVar = fnArg.Arg(0);
    UInt targetFrameVar = GFC_MAX_UINT;
    if (argVar.GetType() == GASValue::STRING)
    {
        GASString sa0Var(argVar.ToString(fnArg.Env));
        if (!spriteVar->GetLabeledFrame(sa0Var.ToCStr(), &targetFrameVar))
            return;
    }
    else
    {
        targetFrameVar = ((UInt)argVar.ToNumber(fnArg.Env)) - 1;
    }

    spriteVar->GotoFrame(targetFrameVar);
    spriteVar->SetPlayState(GFxMovie::Playing);
}

// FUNCTION: 0x00968430
void GFx_SpriteGotoAndStop(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    if (fnArg.NArgs < 1)
    {
        spriteVar->LogScriptError("Error: GFx_SpriteGotoAndStop needs one arg\n");
        return;
    }

    const GASValue &argVar = fnArg.Arg(0);
    UInt targetFrameVar = GFC_MAX_UINT;
    if (argVar.GetType() == GASValue::STRING)
    {
        GASString sa0Var(argVar.ToString(fnArg.Env));
        if (!spriteVar->GetLabeledFrame(sa0Var.ToCStr(), &targetFrameVar))
            return;
    }
    else
    {
        targetFrameVar = ((UInt)argVar.ToNumber(fnArg.Env)) - 1;
    }

    spriteVar->GotoFrame(targetFrameVar);
    spriteVar->SetPlayState(GFxMovie::Stopped);
}

// FUNCTION: 0x00968540
void GFx_SpriteRemoveMovieClip(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    if (spriteVar->GetDepth() < 16384)
    {
        spriteVar->LogScriptWarning("%s.removeMovieClip() failed - depth must be >= 0\n",
                                    spriteVar->GetName().ToCStr());
        return;
    }
    spriteVar->RemoveDisplayObject();
}

// FUNCTION: 0x00968580
void GFx_SpriteGetBounds(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    GFxASCharacter *objVar = (fnArg.NArgs > 0) ? fnArg.Arg(0).ToASCharacter(fnArg.Env) : spriteVar;
    GFxSprite *targetVar = objVar ? objVar->ToSprite() : 0;

    GRectF bVar(0);
    GRenderer::Matrix matrixVar;

    if (targetVar)
    {

        if (targetVar != spriteVar)
        {
            matrixVar.SetInverse(targetVar->GetWorldMatrix());
            matrixVar *= spriteVar->GetWorldMatrix();
        }

        matrixVar.EncloseTransform(&bVar, spriteVar->GetBounds(GRenderer::Matrix()));
    }

    GPtr<GASObject> resultVar = *new GASObject;
    GASStringContext *scVar = fnArg.Env->GetSC();
    resultVar->SetMemberRaw(scVar, scVar->GetBuiltin(GASBuiltin_xMin), TwipsToPixels(Double(bVar.Left)));
    resultVar->SetMemberRaw(scVar, scVar->GetBuiltin(GASBuiltin_xMax), TwipsToPixels(Double(bVar.Right)));
    resultVar->SetMemberRaw(scVar, scVar->GetBuiltin(GASBuiltin_yMin), TwipsToPixels(Double(bVar.Top)));
    resultVar->SetMemberRaw(scVar, scVar->GetBuiltin(GASBuiltin_yMax), TwipsToPixels(Double(bVar.Bottom)));

    fnArg.Result->SetAsObject(resultVar.GetPtr());
}

// FUNCTION: 0x00968830
void GFx_SpriteLocalToGlobal(const GASFnCall &fnArg)
{
    fnArg.Result->SetUndefined();
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL || fnArg.NArgs < 1)
        return;

    GASStringContext *scVar = fnArg.Env->GetSC();
    GASObjectInterface *objVar = fnArg.Arg(0).ToObjectInterface(fnArg.Env);
    if (!objVar)
        return;

    GASValue xvalVar, yvalVar;
    objVar->GetMemberRaw(scVar, scVar->GetBuiltin(GASBuiltin_x), &xvalVar);
    objVar->GetMemberRaw(scVar, scVar->GetBuiltin(GASBuiltin_y), &yvalVar);
    if (!xvalVar.IsNumber() || !yvalVar.IsNumber())
        return;

    GPointF ptVar((Float)GFC_PIXELS_TO_TWIPS(xvalVar.ToNumber(fnArg.Env)),
                  (Float)GFC_PIXELS_TO_TWIPS(yvalVar.ToNumber(fnArg.Env)));
    ptVar = spriteVar->GetWorldMatrix().Transform(ptVar);
    objVar->SetMemberRaw(scVar, scVar->GetBuiltin(GASBuiltin_x), TwipsToPixels(Double(ptVar.x)));
    objVar->SetMemberRaw(scVar, scVar->GetBuiltin(GASBuiltin_y), TwipsToPixels(Double(ptVar.y)));
}

// FUNCTION: 0x00968A40
void GFx_SpriteGlobalToLocal(const GASFnCall &fnArg)
{
    fnArg.Result->SetUndefined();
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL || fnArg.NArgs < 1)
        return;

    GASStringContext *scVar = fnArg.Env->GetSC();
    GASObjectInterface *objVar = fnArg.Arg(0).ToObjectInterface(fnArg.Env);
    if (!objVar)
        return;

    GASValue xvalVar, yvalVar;
    objVar->GetMemberRaw(scVar, scVar->GetBuiltin(GASBuiltin_x), &xvalVar);
    objVar->GetMemberRaw(scVar, scVar->GetBuiltin(GASBuiltin_y), &yvalVar);
    if (!xvalVar.IsNumber() || !yvalVar.IsNumber())
        return;

    GPointF ptVar((Float)GFC_PIXELS_TO_TWIPS(xvalVar.ToNumber(fnArg.Env)),
                  (Float)GFC_PIXELS_TO_TWIPS(yvalVar.ToNumber(fnArg.Env)));
    ptVar = spriteVar->GetWorldMatrix().TransformByInverse(ptVar);
    objVar->SetMemberRaw(scVar, scVar->GetBuiltin(GASBuiltin_x), TwipsToPixels(Double(ptVar.x)));
    objVar->SetMemberRaw(scVar, scVar->GetBuiltin(GASBuiltin_y), TwipsToPixels(Double(ptVar.y)));
}

// FUNCTION: 0x00968C50
void GFx_SpriteHitTest(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    fnArg.Result->SetBool(0);

    GRectF spriteLocalBoundsVar = spriteVar->GetBounds(GRenderer::Matrix());
    if (spriteLocalBoundsVar.IsNull())
        return;

    if (fnArg.NArgs >= 2)
    {
        UInt8 hitTestMaskVar = 0;

        GPointF ptVar((Float)GFC_PIXELS_TO_TWIPS(fnArg.Arg(0).ToNumber(fnArg.Env)),
                      (Float)GFC_PIXELS_TO_TWIPS(fnArg.Arg(1).ToNumber(fnArg.Env)));
        if (fnArg.NArgs >= 3)
            hitTestMaskVar |= (fnArg.Arg(2).ToBool(fnArg.Env)) ? GFxCharacter::HitTest_TestShape : 0;
        if (fnArg.NArgs >= 4)
            hitTestMaskVar |= (fnArg.Arg(3).ToBool(fnArg.Env)) ? GFxCharacter::HitTest_IgnoreInvisible : 0;

        GPointF tSprVar = spriteVar->GetLevelMatrix().TransformByInverse(ptVar);

        if (spriteVar->DoesScale9GridExist())
        {
            fnArg.Result->SetBool(spriteVar->PointTestLocal(tSprVar, hitTestMaskVar));
        }
        else
        {
            if (spriteLocalBoundsVar.Contains(tSprVar))
            {
                if (!(hitTestMaskVar & GFxCharacter::HitTest_TestShape))
                    fnArg.Result->SetBool(true);
                else
                    fnArg.Result->SetBool(spriteVar->PointTestLocal(tSprVar, hitTestMaskVar));
            }
            else
                fnArg.Result->SetBool(false);
        }
    }
    else if (fnArg.NArgs == 1)
    {

        const GASValue &argVar = fnArg.Arg(0);
        GFxSprite *targetVar = NULL;
        if (argVar.IsCharacter())
        {
            GFxASCharacter *charVar = argVar.ToASCharacter(fnArg.Env);
            targetVar = charVar ? charVar->ToSprite() : 0;
        }
        else
        {

            GASString varNameVar = argVar.ToString(fnArg.Env);
            GASValue resultVar;
            if (fnArg.Env->GetVariable(varNameVar, &resultVar))
            {
                GFxASCharacter *charVar = resultVar.ToASCharacter(fnArg.Env);
                targetVar = charVar ? charVar->ToSprite() : 0;
            }
        }
        if (!targetVar)
            return;

        GRectF targetLocalRectVar = targetVar->GetBounds(GRenderer::Matrix());
        if (targetLocalRectVar.IsNull())
            return;

        GRectF spriteWorldRectVar = spriteVar->GetWorldMatrix().EncloseTransform(spriteLocalBoundsVar);
        GRectF targetWorldRectVar = targetVar->GetWorldMatrix().EncloseTransform(targetLocalRectVar);
        fnArg.Result->SetBool(spriteWorldRectVar.Intersects(targetWorldRectVar));
    }
}

// FUNCTION: 0x00969000
void GFxSprite::SetNoLine()
{
    if (!pDrawingAPI)
        pDrawingAPI = *new GFxDrawingContext;
    if (!pDrawingAPI->HasNoLine())
    {
        AcquirePath(false);
        pDrawingAPI->SetNoLine();
    }
}

// FUNCTION: 0x00969080
void GFxSprite::SetNoFill()
{
    AcquirePath(true);
    pDrawingAPI->SetNoFill();
}

// FUNCTION: 0x009690A0
void GFxSprite::SetLineStyle(Float lineWidth, UInt rgba, bool hinting, GFxLineStyle::LineStyle scaling,
                             GFxLineStyle::LineStyle caps, GFxLineStyle::LineStyle joins, Float miterLimit)
{
    if (!pDrawingAPI)
        pDrawingAPI = *new GFxDrawingContext;
    if (rgba & 0xFF000000)
    {
        if (lineWidth <= 0.0f)
            lineWidth = TwipsToPixels(1.0f);
        GFxDrawingContext *pdrawing = pDrawingAPI;
        lineWidth = PixelsToTwips(lineWidth);
        if (!pdrawing->SameLineStyle(lineWidth, rgba, hinting, scaling, caps, joins, miterLimit))
        {
            AcquirePath(false);
            pDrawingAPI->SetLineStyle(lineWidth, rgba, hinting, scaling, caps, joins, miterLimit);
        }
    }
    else if (!pDrawingAPI->HasNoLine())
    {
        AcquirePath(false);
        pDrawingAPI->SetNoLine();
    }
}

// FUNCTION: 0x009691D0
GFxFillStyle *GFxSprite::BeginFill()
{
    AcquirePath(true);
    return pDrawingAPI->SetNewFill();
}

// FUNCTION: 0x009691F0
GFxFillStyle *GFxSprite::CreateLineComplexFill()
{
    AcquirePath(true);
    return pDrawingAPI->CreateLineComplexFill();
}

// FUNCTION: 0x00969210
void GFxSprite::BeginFill(UInt rgbaArg)
{
    AcquirePath(true);
    pDrawingAPI->SetFill(rgbaArg);
}

// FUNCTION: 0x00969230
void GFxSprite::BeginBitmapFill(GFxFillType fillTypeArg, GFxImageResource *imageResArg, const Matrix &mtxArg)
{
    AcquirePath(true);
    pDrawingAPI->SetBitmapFill(fillTypeArg, imageResArg, mtxArg);
}

// FUNCTION: 0x00969260
void GFxSprite::MoveTo(Float xArg, Float yArg)
{
    AcquirePath(false);
    pDrawingAPI->MoveTo(PixelsToTwips(xArg), PixelsToTwips(yArg));
    InvalidatePointTestCache();
}

// FUNCTION: 0x00966B30
bool GFxSprite::AcquirePath(bool newShapeFlagArg)
{
    if (!pDrawingAPI)
        pDrawingAPI = *new GFxDrawingContext;
    SetDirtyFlag();
    InvalidatePointTestCache();
    return pDrawingAPI->AcquirePath(newShapeFlagArg);
}

// FUNCTION: 0x009692A0
void GFx_SpriteBeginFill(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    if (fnArg.NArgs > 0)
    {
        UInt rgbaVar = UInt(fnArg.Arg(0).ToNumber(fnArg.Env)) | 0xFF000000;
        if (fnArg.NArgs > 1)
        {

            Float alphaVar = ((Float)fnArg.Arg(1).ToNumber(fnArg.Env)) * 255.0f / 100.0f;
            rgbaVar &= 0xFFFFFF;
            rgbaVar |= UInt(GTL::gclamp(alphaVar, 0.0f, 255.0f)) << 24;
        }
        spriteVar->BeginFill(rgbaVar);
    }
    else
    {
        spriteVar->SetNoFill();
    }
}

// FUNCTION: 0x009693C0
static void GFx_SpriteCreateGradient(const GASFnCall &fnArg, GFxFillStyle *fillStyleArg)
{

    GASObject *argVar = 0;
    if (fnArg.NArgs > 0)
    {
        GASString fillTypeStrVar(fnArg.Arg(0).ToString(fnArg.Env));

        if (fnArg.NArgs > 1 && (argVar = fnArg.Arg(1).ToObject(fnArg.Env)) &&
            argVar->GetObjectType() == GASObjectInterface::Object_Array)
        {
            const GASArrayObject *colorsVar = static_cast<const GASArrayObject *>(argVar);
            if (fnArg.NArgs > 2 && (argVar = fnArg.Arg(2).ToObject(fnArg.Env)) &&
                argVar->GetObjectType() == GASObjectInterface::Object_Array)
            {
                const GASArrayObject *alphasVar = static_cast<const GASArrayObject *>(argVar);
                if (fnArg.NArgs > 3 && (argVar = fnArg.Arg(3).ToObject(fnArg.Env)) &&
                    argVar->GetObjectType() == GASObjectInterface::Object_Array)
                {
                    const GASArrayObject *ratiosVar = static_cast<const GASArrayObject *>(argVar);
                    if (fnArg.NArgs > 4 && colorsVar->GetSize() > 0 && colorsVar->GetSize() == alphasVar->GetSize() &&
                        colorsVar->GetSize() == ratiosVar->GetSize())
                    {
                        GMatrix2D matrixVar;
                        GASValue vVar;
                        GASStringContext *scVar = fnArg.Env->GetSC();

                        argVar = fnArg.Arg(4).ToObject(fnArg.Env);

#ifndef GFC_NO_FXPLAYER_AS_MATRIX
                        if (argVar->GetObjectType() == GASObjectInterface::Object_Matrix)
                        {
                            matrixVar = static_cast<GASMatrixObject *>(argVar)->GetMatrix(fnArg.Env);
                        }
                        else
#endif
                        {
                            if (argVar->GetConstMemberRaw(scVar, "matrixType", &vVar) &&
                                vVar.ToString(fnArg.Env) == "box")
                            {
                                Float xVar = 0;
                                Float yVar = 0;
                                Float wVar = 100;
                                Float hVar = 100;
                                Float rVar = 0;
                                if (argVar->GetConstMemberRaw(scVar, "x", &vVar))
                                    xVar = (Float)vVar.ToNumber(fnArg.Env);
                                if (argVar->GetConstMemberRaw(scVar, "y", &vVar))
                                    yVar = (Float)vVar.ToNumber(fnArg.Env);
                                if (argVar->GetConstMemberRaw(scVar, "w", &vVar))
                                    wVar = (Float)vVar.ToNumber(fnArg.Env);
                                if (argVar->GetConstMemberRaw(scVar, "h", &vVar))
                                    hVar = (Float)vVar.ToNumber(fnArg.Env);
                                if (argVar->GetConstMemberRaw(scVar, "r", &vVar))
                                    rVar = (Float)vVar.ToNumber(fnArg.Env);

                                xVar += wVar / 2;
                                yVar += hVar / 2;
                                wVar *= GASGradientBoxMagicNumber;
                                hVar *= GASGradientBoxMagicNumber;

                                matrixVar.AppendRotation(rVar);
                                matrixVar.AppendScaling(wVar, hVar);
                                matrixVar.AppendTranslation(xVar, yVar);
                            }
                            else
                            {

                                if (argVar->GetConstMemberRaw(scVar, "a", &vVar))
                                    matrixVar.M_[0][0] = (Float)vVar.ToNumber(fnArg.Env) * GASGradientBoxMagicNumber;
                                if (argVar->GetConstMemberRaw(scVar, "d", &vVar))
                                    matrixVar.M_[0][1] = (Float)vVar.ToNumber(fnArg.Env) * GASGradientBoxMagicNumber;
                                if (argVar->GetConstMemberRaw(scVar, "g", &vVar))
                                    matrixVar.M_[0][2] = (Float)vVar.ToNumber(fnArg.Env);
                                if (argVar->GetConstMemberRaw(scVar, "b", &vVar))
                                    matrixVar.M_[1][0] = (Float)vVar.ToNumber(fnArg.Env) * GASGradientBoxMagicNumber;
                                if (argVar->GetConstMemberRaw(scVar, "e", &vVar))
                                    matrixVar.M_[1][1] = (Float)vVar.ToNumber(fnArg.Env) * GASGradientBoxMagicNumber;
                                if (argVar->GetConstMemberRaw(scVar, "h", &vVar))
                                    matrixVar.M_[1][2] = (Float)vVar.ToNumber(fnArg.Env);
                            }
                        }

                        int spreadMethodVar = 0;
                        bool linearRGBVar = false;
                        Float focalPointRatioVar = 0;
                        if (fnArg.NArgs > 5)
                        {
                            GASString strVar(fnArg.Arg(5).ToString(fnArg.Env));

                            if (strVar == "reflect")
                                spreadMethodVar = 1;
                            else if (strVar == "repeat")
                                spreadMethodVar = 2;

                            if (fnArg.NArgs > 6)
                            {
                                linearRGBVar = fnArg.Arg(6).ToString(fnArg.Env) == "linearRGB";
                                if (fnArg.NArgs > 7)
                                {
                                    focalPointRatioVar = (Float)(fnArg.Arg(7).ToNumber(fnArg.Env));
                                    if (focalPointRatioVar < -1)
                                        focalPointRatioVar = -1;
                                    if (focalPointRatioVar > 1)
                                        focalPointRatioVar = 1;
                                }
                            }
                        }

                        GFxFillType fillTypeVar = GFxFill_LinearGradient;
                        if (fillTypeStrVar == "radial")
                        {
                            fillTypeVar = GFxFill_RadialGradient;
                            if (focalPointRatioVar != 0)
                                fillTypeVar = GFxFill_FocalPointGradient;
                        }

                        GPtr<GFxGradientData> gradientDataVar =
                            *new GFxGradientData(fillTypeVar, (UInt16)colorsVar->GetSize(), linearRGBVar);

                        if (gradientDataVar)
                        {
                            gradientDataVar->SetFocalRatio(focalPointRatioVar);

                            for (int iVar = 0; iVar < colorsVar->GetSize(); iVar++)
                            {
                                UInt rgbaVar = UInt(colorsVar->GetElementPtr(iVar)->ToNumber(fnArg.Env)) | 0xFF000000;

                                Float alphaVar =
                                    ((Float)alphasVar->GetElementPtr(iVar)->ToNumber(fnArg.Env)) * 255.0f / 100.0f;
                                rgbaVar &= 0xFFFFFF;
                                rgbaVar |= UInt(GTL::gclamp(alphaVar, 0.0f, 255.0f)) << 24;

                                Float ratioVar = (Float)ratiosVar->GetElementPtr(iVar)->ToNumber(fnArg.Env);
                                ratioVar = GTL::gclamp(ratioVar, 0.0f, 255.0f);

                                GFxGradientRecord &recordVar = (*gradientDataVar)[iVar];
                                recordVar.Ratio = (UByte)ratioVar;
                                recordVar.Color = rgbaVar;
                            }

                            fillStyleArg->SetGradientFill(fillTypeVar, gradientDataVar, matrixVar);
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x00969C00
void GFx_SpriteBeginGradientFill(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    GFxFillStyle *fillStyleVar = spriteVar->BeginFill();
    if (fillStyleVar)
        GFx_SpriteCreateGradient(fnArg, fillStyleVar);
}

// FUNCTION: 0x00969C30
void GFx_SpriteLineGradientStyle(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    GFxFillStyle *fillStyleVar = spriteVar->CreateLineComplexFill();
    if (fillStyleVar)
        GFx_SpriteCreateGradient(fnArg, fillStyleVar);
}

// FUNCTION: 0x00969C60
void GFx_SpriteBeginBitmapFill(const GASFnCall &fnArg)
{

    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    if (fnArg.NArgs > 0)
    {
        GPtr<GASObject> objVar = fnArg.Arg(0).ToObject(fnArg.Env);
        if (!objVar || objVar->GetObjectType() != GASObject::Object_BitmapData)
            return;

        GASBitmapData *bmpDataVar = static_cast<GASBitmapData *>(objVar.GetPtr());
        GFxImageResource *imageResVar = bmpDataVar->GetImage();
        if (!imageResVar)
            return;

        GMatrix2D matrixVar;
        bool repeatVar = true;
        bool smoothingVar = false;

        if (fnArg.NArgs > 1)
        {
#ifndef GFC_NO_FXPLAYER_AS_MATRIX
            GASObject *argVar = fnArg.Arg(1).ToObject(fnArg.Env);
            if (argVar && argVar->GetObjectType() == GASObjectInterface::Object_Matrix)
            {
                matrixVar = static_cast<GASMatrixObject *>(argVar)->GetMatrix(fnArg.Env);
            }
#endif

            if (fnArg.NArgs > 2)
            {
                repeatVar = fnArg.Arg(2).ToBool(fnArg.Env);
                if (fnArg.NArgs > 3)
                {
                    smoothingVar = fnArg.Arg(3).ToBool(fnArg.Env);
                }
            }
        }

        GFxFillType fillTypeVar;

        if (smoothingVar)
        {
            if (repeatVar)
                fillTypeVar = GFxFill_TiledSmoothImage;
            else
                fillTypeVar = GFxFill_ClippedSmoothImage;
        }
        else
        {
            if (repeatVar)
                fillTypeVar = GFxFill_TiledImage;
            else
                fillTypeVar = GFxFill_ClippedImage;
        }

        spriteVar->BeginBitmapFill(fillTypeVar, imageResVar, matrixVar);
    }
}

// FUNCTION: 0x00969DD0
void GFx_SpriteEndFill(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;
    spriteVar->EndFill();
}

void GFxSprite::EndFill()
{
    AcquirePath(true);
    pDrawingAPI->SetNoFill();
}

// FUNCTION: 0x00969DF0
void GFx_SpriteLineStyle(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    if (fnArg.NArgs > 0)
    {
        Float lineWidthVar = (Float)(fnArg.Arg(0).ToNumber(fnArg.Env));
        UInt rgbaVar = 0xFF000000;
        bool hintingVar = false;
        GFxLineStyle::LineStyle scalingVar = GFxLineStyle::LineScaling_Normal;
        GFxLineStyle::LineStyle capsVar = GFxLineStyle::LineCap_Round;
        GFxLineStyle::LineStyle joinsVar = GFxLineStyle::LineJoin_Round;
        Float miterLimitVar = 3.0f;

        if (fnArg.NArgs > 1)
        {
            rgbaVar = UInt(fnArg.Arg(1).ToNumber(fnArg.Env)) | 0xFF000000;

            if (fnArg.NArgs > 2)
            {
                Float alphaVar = ((Float)fnArg.Arg(2).ToNumber(fnArg.Env)) * 255.0f / 100.0f;

                rgbaVar &= 0xFFFFFF;
                rgbaVar |= UInt(GTL::gclamp(alphaVar, 0.0f, 255.0f)) << 24;

                if (fnArg.NArgs > 3)
                {
                    hintingVar = fnArg.Arg(3).ToBool(fnArg.Env);

                    if (fnArg.NArgs > 4)
                    {
                        GASString strVar(fnArg.Arg(4).ToString(fnArg.Env));
                        if (strVar == "none")
                            scalingVar = GFxLineStyle::LineScaling_None;
                        else if (strVar == "vertical")
                            scalingVar = GFxLineStyle::LineScaling_Vertical;
                        else if (strVar == "horizontal")
                            scalingVar = GFxLineStyle::LineScaling_Horizontal;

                        if (fnArg.NArgs > 5)
                        {
                            strVar = fnArg.Arg(5).ToString(fnArg.Env);
                            if (strVar == "none")
                                capsVar = GFxLineStyle::LineCap_None;
                            else if (strVar == "square")
                                capsVar = GFxLineStyle::LineCap_Square;

                            if (fnArg.NArgs > 6)
                            {
                                strVar = fnArg.Arg(6).ToString(fnArg.Env);
                                if (strVar == "miter")
                                    joinsVar = GFxLineStyle::LineJoin_Miter;
                                else if (strVar == "bevel")
                                    joinsVar = GFxLineStyle::LineJoin_Bevel;

                                if (fnArg.NArgs > 7)
                                {
                                    miterLimitVar = (Float)(fnArg.Arg(7).ToNumber(fnArg.Env));
                                    if (miterLimitVar < 1.0f)
                                        miterLimitVar = 1.0f;
                                    if (miterLimitVar > 255.0f)
                                        miterLimitVar = 255.0f;
                                }
                            }
                        }
                    }
                }
            }
        }
        spriteVar->SetLineStyle(lineWidthVar, rgbaVar, hintingVar, scalingVar, capsVar, joinsVar, miterLimitVar);
    }
    else
    {
        spriteVar->SetNoLine();
    }
}

// FUNCTION: 0x0096A160
void GFx_SpriteMoveTo(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    if (fnArg.NArgs >= 2)
    {
        Float xVar = (Float)(fnArg.Arg(0).ToNumber(fnArg.Env));
        Float yVar = (Float)(fnArg.Arg(1).ToNumber(fnArg.Env));
        spriteVar->MoveTo(xVar, yVar);
    }
}

// FUNCTION: 0x0096A1D0
void GASMovieClipObject::Set__proto__(GASStringContext *scArg, GASObject *rotoObjArg)
{
    GASObject::Set__proto__(scArg, rotoObjArg);
    if (rotoObjArg && rotoObjArg->GetObjectType() != Object_MovieClipObject)
    {

        struct MemberVisitor : GASObjectInterface::MemberVisitor
        {
            GPtr<GASMovieClipObject> obj;
            GASStringContext *pStringContext;

            // FUNCTION: 0x00966DB0
            MemberVisitor(GASStringContext *scArg, GASMovieClipObject *_objArg) : obj(_objArg), pStringContext(scArg)
            {
            }

            // FUNCTION: 0x00966DE0
            virtual void Visit(const GASString &nameArg, const GASValue &valArg, UByte flagsArg)
            {
                GUNUSED2(valArg, flagsArg);
                if (IsButtonEventName(pStringContext, nameArg))
                {
                    obj->SetHasButtonHandlers(true);
                }
            }
        } visitorVar(scArg, this);
        pProto->VisitMembers(scArg, &visitorVar,
                             GASObjectInterface::VisitMember_Prototype | GASObjectInterface::VisitMember_DontEnum);
    }
}

// FUNCTION: 0x00966E00
bool GASMovieClipObject::ActsAsButton() const
{
    if ((DynButtonHandlerCount != 0) || HasButtonHandlers)
        return true;
    for (GASObject *protoVar = pProto; protoVar != 0; protoVar = protoVar->Get__proto__())
    {
        if (pProto->GetObjectType() == Object_MovieClipObject)
        {

            GASMovieClipProto *rotoVar = static_cast<GASMovieClipProto *>(protoVar);
            return rotoVar->ActsAsButton();
        }
    }
    return false;
}

// Initializes settings and retains three optional references.

// rendererString / rendererFloat go to the sprite before the member is stored.
// FUNCTION: 0x0096A240
bool GASMovieClipObject::SetMemberRaw(GASStringContext *psc, const GASString &name, const GASValue &val,
                                      const GASPropFlags &flags)
{
    GPtr<GFxSprite> sprite = GetSprite();
    if (!sprite || sprite->GetASRootMovie() != sprite.GetPtr())
        TrackMemberButtonHandler(psc, name);
    if (sprite && name.IsBuiltin())
    {
        if (name == psc->pContext->GetBuiltin(GASBuiltin_rendererString))
            sprite->SetRendererString(val.ToString(sprite->GetASEnvironment()));
        else if (name == psc->pContext->GetBuiltin(GASBuiltin_rendererFloat))
            sprite->SetRendererFloat(Float(val.ToNumber(sprite->GetASEnvironment())));
    }
    return GASObject::SetMemberRaw(psc, name, val, flags);
}

// FUNCTION: 0x0096A330 GASPrototype<GASMovieClipObject,GASEnvironment>::InitFunctionMembers

// FUNCTION: 0x0096A440 GASPrototype<GASMovieClipObject,GASEnvironment>::SetConstructor

// FUNCTION: 0x0096A4B0 std::garray<GFxDisplayList::DisplayEntry>::resize_impl

// FUNCTION: 0x0096A590
void GFxSprite::ExecuteFrame0Events()
{
    if (!IsOnEventLoadCalled())
    {
        SetOnEventLoadCalled();
        ExecuteFrameTags(0);
        const GFxEventId load(GFxEventId::Event_Load);
        GFxMovieRoot::ActionEntry *entry = pRoot->InsertEmptyAction(GFxMovieRoot::AP_Load);
        entry->Type = GFxMovieRoot::ActionEntry::Entry_Event;
        entry->pCharacter = GetCharacterHandle();
        GPtr<GASActionBuffer> &buffer = entry->pActionBuffer;
        if (buffer) // HACK(0x0096A590): splitting the clear keeps the character in ESI and the entry in EDI.
            buffer.Clear();
        else
            buffer.NullWithoutRelease();
        entry->EventId = load;
    }
}

// FUNCTION: 0x0096A660
GRectF GFxSprite::GetBounds(const Matrix &transformArg) const
{
    GFxCharacter *chVar;
    UInt iVar, nVar = DisplayList.GetCharacterCount();
    GRectF rVar(0);
    GRectF tempRectVar;
    Matrix mVar;

    for (iVar = 0; iVar < nVar; iVar++)
    {
        chVar = DisplayList.GetCharacter(iVar);
        if (chVar != NULL && chVar->GetVisible())
        {

            mVar = transformArg;
            mVar *= chVar->GetMatrix();

            tempRectVar = chVar->GetBounds(mVar);

            if (!tempRectVar.IsEmpty())
            {
                if (!rVar.IsEmpty())
                    rVar.Union(tempRectVar);
                else
                    rVar = tempRectVar;
            }
        }
    }

    if (pDrawingAPI)
    {
        pDrawingAPI->ComputeBound(&tempRectVar);
        if (!tempRectVar.IsEmpty())
        {
            tempRectVar = transformArg.EncloseTransform(tempRectVar);
            if (!rVar.IsEmpty())
                rVar.Union(tempRectVar);
            else
                rVar = tempRectVar;
        }
    }

    return rVar;
}

// FUNCTION: 0x0096A960
GRectF GFxSprite::GetRectBounds(const Matrix &transformArg) const
{
    GFxCharacter *chVar;
    UInt iVar, nVar = DisplayList.GetCharacterCount();
    GRectF rVar(0);
    GRectF tempRectVar;
    Matrix mVar;

    for (iVar = 0; iVar < nVar; iVar++)
    {
        chVar = DisplayList.GetCharacter(iVar);
        if (chVar != NULL)
        {

            mVar = transformArg;
            mVar *= chVar->GetMatrix();

            tempRectVar = chVar->GetRectBounds(mVar);

            if (!tempRectVar.IsEmpty())
            {
                if (!rVar.IsEmpty())
                    rVar.Union(tempRectVar);
                else
                    rVar = tempRectVar;
            }
        }
    }
    return rVar;
}

// FUNCTION: 0x0096AB20
void GFxSprite::Restart()
{
    CurrentFrame = 0;
    RollOverCnt = 0;
    PlayStatePriv = GFxMovie::Playing;
    Flags = (Flags & ~Flags_HasLoopedPriv) | Flags_UpdateFrame;

    ExecuteFrameTags(0, false, false, GFxActionPriority::AP_Frame);
    DisplayList.RemoveMarkedObjects();
    SetDirtyFlag();
}

// FUNCTION: 0x0096AB70
void GFxSprite::AdvanceFrame(bool nextFrameArg, Float framePosArg)
{
    if (IsAdvanceDisabled())
        return;

    GPtr<GFxSprite> thisPtrVar(this);

    GASSERT(pDef && pRoot != NULL);

    if (pRoot->MouseCursorCount > 0)
        GFxASCharacter::DoMouseDrag();

    GFxMovieRoot::ActionEntry *childInitClipPosVar = pRoot->ActionQueue.GetInsertEntry(GFxMovieRoot::AP_InitClip);
    GFxMovieRoot::ActionEntry *childActionPosVar = pRoot->ActionQueue.GetInsertEntry(GFxMovieRoot::AP_Frame);

    if (nextFrameArg)
    {

        if (PlayStatePriv == GFxMovie::Playing)
        {
            UInt currentFrame0Var = CurrentFrame;
            IncrementFrameAndCheckForLoop();

            if (CurrentFrame != currentFrame0Var)
            {

                ExecuteInitActionFrameTags(CurrentFrame);

                OnEvent(GFxEventId::Event_EnterFrame);

                ExecuteFrameTags(CurrentFrame);
            }
            else
            {

                OnEvent(GFxEventId::Event_EnterFrame);
            }
        }
        else
        {
            OnEvent(GFxEventId::Event_EnterFrame);
        }

        if (CurrentFrame == 0)
            DisplayList.RemoveMarkedObjects();
    }
    GFxMovieRoot::ActionEntry *saveInitClipPosVar =
        pRoot->ActionQueue.SetInsertEntry(GFxMovieRoot::AP_InitClip, childInitClipPosVar);
    GFxMovieRoot::ActionEntry *saveActionPosVar =
        pRoot->ActionQueue.SetInsertEntry(GFxMovieRoot::AP_Frame, childActionPosVar);

    DisplayList.AdvanceFrame(nextFrameArg, framePosArg);

    if (saveInitClipPosVar != childInitClipPosVar)
        pRoot->ActionQueue.SetInsertEntry(GFxMovieRoot::AP_InitClip, saveInitClipPosVar);
    if (saveActionPosVar != childActionPosVar)
        pRoot->ActionQueue.SetInsertEntry(GFxMovieRoot::AP_Frame, saveActionPosVar);
}

// FUNCTION: 0x00966FD0
void GFxSprite::ExecuteFrameTags(UInt frame, bool stateOnly, bool keepRemoveTags, GFxActionPriority::Priority prio)
{
    GPtr<GFxSprite> self(this);
    if (frame >= GetLoadingFrame())
        return;

    ExecuteInitActionFrameTags(frame);
    const Frame tags = pDef->GetPlaylist(frame);
    for (UInt i = 0; i < tags.GetTagCount(); i++)
    {
        GASExecuteTag *tag = tags.GetTag(i);
        if (keepRemoveTags && tag->IsRemoveTag())
            continue;
        if (stateOnly)
            tag->ExecuteState(this);
        else
            tag->ExecuteWithPriority(this, prio);
    }
}

// FUNCTION: 0x00965DE0
void GFxSprite::ExecuteInitActionFrameTags(UInt frameArg)
{

    if (InitActionsExecuted[frameArg] == false)
    {

        GPtr<GFxSprite> thisPtrVar(this);

        bool markFrameAsVisitedVar = false;

        GFxTimelineDef::Frame initActionsFrameVar;

        if (pDef->GetInitActions(&initActionsFrameVar, frameArg) && initActionsFrameVar.GetTagCount() > 0)
        {

            for (UInt iVar = 0; iVar < initActionsFrameVar.GetTagCount(); iVar++)
            {
                GASExecuteTag *eVar = initActionsFrameVar.GetTag(iVar);
                eVar->Execute(this);
            }
            markFrameAsVisitedVar = true;
        }
        if (markFrameAsVisitedVar)
        {

            InitActionsExecuted[frameArg] = true;
        }
    }
}

// FUNCTION: 0x0096AD00
void GFx_SpriteStartDrag(const GASFnCall &fnArg)
{
    GFxSprite *spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL)
        return;

    GFxMovieRoot::DragState stVar;
    bool lockCenterVar = false;

    if (fnArg.NArgs > 0)
    {
        lockCenterVar = fnArg.Arg(0).ToBool(fnArg.Env);
        if (fnArg.NArgs > 4)
        {
            stVar.Bound = true;
            stVar.BoundLT.x = GFC_PIXELS_TO_TWIPS((Float)fnArg.Arg(1).ToNumber(fnArg.Env));
            stVar.BoundLT.y = GFC_PIXELS_TO_TWIPS((Float)fnArg.Arg(2).ToNumber(fnArg.Env));
            stVar.BoundRB.x = GFC_PIXELS_TO_TWIPS((Float)fnArg.Arg(3).ToNumber(fnArg.Env));
            stVar.BoundRB.y = GFC_PIXELS_TO_TWIPS((Float)fnArg.Arg(4).ToNumber(fnArg.Env));
        }
    }

    stVar.pCharacter = spriteVar;

    stVar.InitCenterDelta(lockCenterVar);

    spriteVar->GetMovieRoot()->SetDragState(stVar);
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

// FUNCTION: 0x0096B020
void GFxSprite::CalcDisplayListHitTestMaskArray(GTL::garray<UByte> *hitTestArg, const GPointF &ptArg,
                                                bool testShapeArg) const
{
    GUNUSED(testShapeArg);

    int iVar, nVar = DisplayList.GetCharacterCount();

    for (iVar = 0; iVar < nVar; iVar++)
    {
        GFxCharacter *maskchVar = DisplayList.GetCharacter(iVar);

        if (maskchVar->GetClipDepth() > 0)
        {
            if (hitTestArg->size() == 0)
            {
                hitTestArg->resize(nVar);
                memset(&(*hitTestArg)[0], 1, nVar);
            }

            GRenderer::Matrix mVar = maskchVar->GetMatrix();
            GPointF pVar = mVar.TransformByInverse(ptArg);

            (*hitTestArg)[iVar] = maskchVar->PointTestLocal(pVar, HitTest_TestShape);

            int kVar = iVar + 1;
            while (kVar < nVar)
            {
                GFxCharacter *chVar = DisplayList.GetCharacter(kVar);
                if (chVar && (chVar->GetDepth() > maskchVar->GetClipDepth()))
                    break;
                (*hitTestArg)[kVar] = (*hitTestArg)[iVar];
                kVar++;
            }
            iVar = kVar - 1;
        }
    }
}

// FUNCTION: 0x0096B200
void GFxSprite::ForceShutdown()
{
    if (ASMovieClipObj)
        ASMovieClipObj->ForceShutdown();
}

// FUNCTION: 0x0096B120
void GASMovieClipObject::ForceShutdown()
{

    for (MemberHash::iterator iterVar = Members.begin(); iterVar != Members.end(); ++iterVar)
    {
        GASValue &valueVar = iterVar->second.Value;
        if (valueVar.IsFunction())
        {
            valueVar.V.FunctionValue.SetLocalFrame(0);
        }
    }
}

// FUNCTION: 0x0096B1B0 std::garray_base<GPtr<GFxASCharacter>,std::garray<GPtr<GFxASCharacter> > >::push_back

// FUNCTION: 0x0096B210
void GFxSprite::FillTabableArray(GTL::garray<GPtr<GFxASCharacter> > &arrayArg, bool *tabIndexedArg,
                                 Bool3W tabChildrenArg)
{
    UInt nVar = DisplayList.GetCharacterCount();
    if (nVar == 0)
        return;

    if (!TabChildren.IsDefined() && !tabChildrenArg.IsDefined())
    {
        GASObject *protoVar = Get__proto__();
        if (protoVar)
        {
            GASValue valVar;
            if (protoVar->GetMemberRaw(ASEnvironment.GetSC(), ASEnvironment.CreateConstString("tabChildren"), &valVar))
                tabChildrenArg = valVar.ToBool(&ASEnvironment);
        }
    }

    if (TabChildren.IsFalse() || tabChildrenArg.IsFalse())
        return;

    for (UInt iVar = 0; iVar < nVar; iVar++)
    {
        GFxCharacter *chVar = DisplayList.GetCharacter(iVar);
        if (chVar != NULL && chVar->IsASCharacter() && chVar->GetVisible())
        {
            GPtr<GFxASCharacter> aschVar = chVar->ToASCharacter();
            if (aschVar->IsTabIndexed() && !(*tabIndexedArg))
            {
                arrayArg.resize(0);
                *tabIndexedArg = true;
            }
            if (aschVar->IsTabable() && (!(*tabIndexedArg) || aschVar->IsTabIndexed()))
                arrayArg.push_back(aschVar);
            aschVar->FillTabableArray(arrayArg, tabIndexedArg, tabChildrenArg);
        }
    }
}

// FUNCTION: 0x0096B3E0 std::ghash<GFxString,unsigned int,GFxString::NoCaseHashFunctor,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghashset_cached_entry<GFxString,GFxString::NoCaseHashFunctor> >::get

// FUNCTION: 0x0096B440 GASPagedStack<GASValue,32>::GASPagedStack<GASValue,32>

// FUNCTION: 0x0096B4F0 GASPagedStack<GPtr<GASFunctionObject> >::GASPagedStack

// The garray<GPtr<GFxSprite> > clear SetHitArea calls folds with
// GFxMovieRoot's other GPtr arrays (0x00951840).
// FUNCTION: 0x0096B5A0 std::garray_base<GPtr<GFxSprite>,std::garray<GPtr<GFxSprite> > >::remove
template void GTL::garray_base<GPtr<GFxSprite>, GTL::garray<GPtr<GFxSprite> > >::remove(UPInt);

// FUNCTION: 0x0096B610
GFxASCharacter *GFxSprite::GetTopMostMouseEntity(const GPointF &point, bool testAll, const GFxASCharacter *ignore)
{
    if (IsHitTestDisableFlagSet() || (!GetVisible() && !pHitAreaHolder) || IsUsedAsMask())
        return NULL;
    if (ignore == this)
        return NULL;

    GRenderer::Matrix local = GetMatrix();
    GPointF localPoint = local.TransformByInverse(point);

    GFxSprite *holder = GetHitArea();
    if (holder)
    {
        GFxASCharacter *parent = holder;
        do
        {
            parent = parent->GetParent();
            if (!parent)
                return NULL;
        } while (parent != this);
        return holder->GetTopMostMouseEntity(localPoint, testAll, ignore);
    }

    int count = DisplayList.GetCharacterCount();
    GFxSprite *mask = GetMask();
    if (mask && mask->IsUsedAsMask() && !mask->IsUnloaded())
    {
        GRenderer::Matrix transform;
        transform.SetInverse(mask->GetWorldMatrix());
        transform.Prepend(GetWorldMatrix());
        GPointF maskPoint = transform.Transform(localPoint);
        if (!mask->PointTestLocal(maskPoint, HitTest_TestShape))
            return NULL;
    }

    GTL::garray<UByte> hitTest;
    CalcDisplayListHitTestMaskArray(&hitTest, localPoint, true);
    for (int index = count - 1; index >= 0; --index)
    {
        GFxCharacter *child = DisplayList.GetCharacter(index);
        if (hitTest.size() && (!hitTest[index] || child->GetClipDepth() > 0))
            continue;
        if (child->IsTopmostLevelFlagSet())
            continue;

        GFxASCharacter *found = child->GetTopMostMouseEntity(localPoint, testAll, ignore);
        if (found && testAll)
            return found;

        if (!ActsAsButton() && (!pHitAreaHolder || !pHitAreaHolder->ActsAsButton()))
        {
            if (found && found != this)
            {
                GFxASCharacter *parent = found->GetParent();
                if (!parent || !parent->GetVisible())
                    return NULL;
                return found;
            }
        }
        else if (found)
        {
            return pHitAreaHolder ? pHitAreaHolder : this;
        }
    }

    if (pDrawingAPI && ActsAsButton() && pDrawingAPI->DefPointTestLocal(localPoint, true, this))
        return this;
    return NULL;
}

// FUNCTION: 0x0096B8B0
void GFxSprite::OnEventUnload()
{
    SPInt idx = GetHitAreaIndex();
    if (idx > -1)
        pRoot->SpritesWithHitArea.remove(idx);
    SetDirtyFlag();

    DisplayList.Clear();
    GFxASCharacter::OnEventUnload();
}

// FUNCTION: 0x0096B8F0
bool GFxSprite::PointTestLocal(const GPointF &ptArg, UInt8 hitTestMaskArg) const
{
    if (IsHitTestDisableFlagSet())
        return false;

    if (!DoesScale9GridExist() && !GetBounds(GRenderer::Matrix()).Contains(ptArg))
        return false;

    if ((hitTestMaskArg & HitTest_IgnoreInvisible) && !GetVisible())
        return false;

    int iVar, nVar = DisplayList.GetCharacterCount();

    GFxSprite *maskVar = GetMask();
    if (maskVar)
    {
        if (maskVar->IsUsedAsMask() && !maskVar->IsUnloaded())
        {
            GRenderer::Matrix matrixVar;
            matrixVar.SetInverse(maskVar->GetWorldMatrix());
            matrixVar *= GetWorldMatrix();
            GPointF pVar = matrixVar.Transform(ptArg);

            if (!maskVar->PointTestLocal(pVar, hitTestMaskArg))
                return false;
        }
    }

    GTL::garray<UByte> hitTestVar;
    CalcDisplayListHitTestMaskArray(&hitTestVar, ptArg, hitTestMaskArg & HitTest_TestShape);

    GRenderer::Matrix mVar;
    GPointF pVar = ptArg;

    for (iVar = nVar - 1; iVar >= 0; iVar--)
    {
        GFxCharacter *chVar = DisplayList.GetCharacter(iVar);

        if ((hitTestMaskArg & HitTest_IgnoreInvisible) && !chVar->GetVisible())
            continue;

        if (hitTestVar.size() && (!hitTestVar[iVar] || chVar->GetClipDepth() > 0))
            continue;

        mVar = chVar->GetMatrix();
        pVar = mVar.TransformByInverse(ptArg);

        if (chVar->PointTestLocal(pVar, hitTestMaskArg))
            return true;
    }

    if (pDrawingAPI)
    {
        if (pDrawingAPI->DefPointTestLocal(ptArg, hitTestMaskArg & HitTest_TestShape, this))
            return true;
    }

    return false;
}

// Updates the associated hit-area owner and maintains its reference in the root's array.
// FUNCTION: 0x0096BB70
void GFxSprite::SetHitArea(GFxASCharacter *phitArea)
{
    GFxSprite *old = GetHitArea();
    if (old)
        old->pHitAreaHolder = 0;
    SPInt idx = GetHitAreaIndex();
    if (phitArea)
    {
        GFxCharacterHandle *handle = phitArea->GetCharacterHandle();
        if (handle)
            handle->AddRef();
        GFxCharacterHandle *&hitArea = pHitArea;
        if (hitArea)
            hitArea->Release();
        hitArea = handle;
        if (idx == -1)
            pRoot->SpritesWithHitArea.push_back(this);
        static_cast<GFxSprite *>(phitArea)->pHitAreaHolder = this;
    }
    else
    {
        if (pHitArea)
            pHitArea->Release();
        pHitArea = 0;
        if (idx > -1)
            pRoot->SpritesWithHitArea.remove(idx);
    }
}

// FUNCTION: 0x0096BC60 GASPagedStack<GASValue>::~GASPagedStack

// FUNCTION: 0x0096BCD0 GASPagedStack<GPtr<GASFunctionObject>,32>::~GASPagedStack
template GASPagedStack<GPtr<GASFunctionObject> >::~GASPagedStack();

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

// FUNCTION: 0x0096BE40 GFxSpriteDef::GetResourceTypeCode

// FUNCTION: 0x0096BE50 GFxSpriteDef::GetFrameRate

// FUNCTION: 0x0096BE60 GFxSpriteDef::GetFileBytes

// FUNCTION: 0x0096BE70 GFxSpriteDef::GetFileURL

// FUNCTION: 0x0096BE80 GFxSpriteDef::SetLoadingPlaylistFrame

// FUNCTION: 0x0096BEA0 GFxSpriteDef::GetPlaylist

// FUNCTION: 0x0096BEC0 GFxSpriteDef::GetFrameRect

// FUNCTION: 0x0096BEE0
void GFx_FindClassAndInitializeClassInstance(const GASFnCall &fnArg)
{
    GASGlobalContext *context = fnArg.Env->GetGC();
    GASFunctionRef constructor;
    const GASString name(fnArg.Arg(0).ToString(fnArg.Env));
    if (!name.IsEmpty())
    {
        if (context->FindRegisteredClass(fnArg.Env->GetSC(), name, &constructor))
        {
            GPtr<GFxSprite> sprite = fnArg.ThisPtr->ToSprite();
            sprite->SetProtoToPrototypeOf(constructor.GetObjectPtr());
            {
                GFxMovieRoot::ActionEntry event(sprite, GFxEventId::Event_Construct);
                event.Execute(sprite->GetMovieRoot());
            }
            GFxMovieRoot::ActionEntry action(sprite, constructor);
            action.Execute(sprite->GetMovieRoot());
        }
        else
        {
            GPtr<GFxSprite> sprite = fnArg.ThisPtr->ToSprite();
            GFxMovieRoot::ActionEntry event(sprite, GFxEventId::Event_Construct);
            event.Execute(sprite->GetMovieRoot());
        }
    }
}

// The movie clip properties GFxASCharacter does not handle.
// FUNCTION: 0x0096C290
bool GFxSprite::SetStandardMember(StandardMember member, const GASValue &val, bool opcode)
{
    if (GFxASCharacter::SetStandardMember(member, val, opcode))
        return true;

    switch (member)
    {
    case M_currentframe:
    case M_totalframes:
    case M_framesloaded:
        // read-only
        return true;

    case M_lockroot:
        SetLockRoot(val.ToBool(GetASEnvironment()));
        return true;

    case M_focusEnabled:
        FocusEnabled = val.ToBool(GetASEnvironment());
        return true;

    case M_tabChildren:
        TabChildren = val.ToBool(GetASEnvironment());
        return true;

    case M_hitTestDisable:
        if (!GetASEnvironment()->CheckExtensions())
            break;
        SetHitTestDisableFlag(val.ToBool(GetASEnvironment()));
        return true;

    case M_hitArea: {
        GFxASCharacter *area = val.ToASCharacter(GetASEnvironment());
        if (area && area->IsSprite())
        {
            SetHitArea(area);
            return true;
        }
        SetHitArea(0);
        return false;
    }

    case M_scale9Grid: {
        if (GetASEnvironment()->GetVersion() < 8)
            break;
        GASEnvironment *env = GetASEnvironment();
        GASObject *obj = val.ToObject(env);
        if (obj && obj->GetObjectType() == Object_Rectangle)
        {
            GASRect rect;
            static_cast<GASRectangleObject *>(obj)->GetProperties(env, rect);
            GFxScale9Grid grid;
            grid.x = PixelsToTwips(Float(rect.Left));
            grid.y = PixelsToTwips(Float(rect.Top));
            grid.w = PixelsToTwips(Float(rect.Width()));
            grid.h = PixelsToTwips(Float(rect.Height()));
            SetScale9Grid(&grid);
        }
        else
            SetScale9Grid(0);
        return true;
    }
    }
    return false;
}

// FUNCTION: 0x0096C520
void GFxSprite::OnEventLoad()
{

    const GFxActionPriority::Priority rioVar =
        HasEventHandler(GFxEventId::Event_Load) ? GFxActionPriority::AP_ClipEventLoad : GFxActionPriority::AP_Load;
    pRoot->InsertEmptyAction(rioVar)->SetAction(this, GFxEventId::Event_Load);

    ExecuteFrameTags(0, false, false, rioVar);

    pRoot->ActionQueue.FlushOnLoadQueues();

    const UPInt count = pRoot->SpritesWithHitArea.size();
    for (UPInt i = 0; i < count; ++i)
    {
        if (this == pRoot->SpritesWithHitArea[i]->GetHitArea())
            pRoot->SpritesWithHitArea[i]->SetHitArea(this);
    }
}

// FUNCTION: 0x0096C670
GFxSpriteDef::GFxSpriteDef(GFxMovieDataDef *mdArg)
    : pMovieDef(mdArg), FrameCount(0), LoadingFrame(0), pScale9Grid(0), ButtonFrameFlags(0)
{
    GASSERT(pMovieDef);
}

// FUNCTION: 0x0096C6C0 GFxSpriteDef::`scalar deleting destructor'

// FUNCTION: 0x0096C6E0 std::ghash_set::set

// FUNCTION: 0x0096C750
GASEnvironment::GASEnvironment()
    : Target(0), IsInvalidTarget(false), pASLogger(NULL), Exception(GASValue::UNSET), ExecDepth(0), InFinally(0)
{
}

// FUNCTION: 0x0096C7F0
GASEnvironment::~GASEnvironment()
{
}

// FUNCTION: 0x0096C8C0 GASEnvironment::`scalar deleting destructor'

// FUNCTION: 0x0096C8E0
GASMovieClipObject::GASMovieClipObject(GASGlobalContext *gCtxtArg, GFxSprite *spriteArg) : pSprite(spriteArg)
{
    commonInit();
    GASStringContext *scVar = spriteArg->GetASEnvironment()->GetSC();
    Set__proto__(scVar, gCtxtArg->GetPrototype(GASBuiltin_MovieClip));
}

// FUNCTION: 0x0096C980
void GFxSpriteDef::AddFrameName(const char *nameArg, GFxLog *logArg)
{
    GASSERT(LoadingFrame >= 0 && LoadingFrame < FrameCount);

    GFxString nVar = nameArg;
    UInt currentlyAssignedVar = 0;
    if (NamedFrames.get(nVar, &currentlyAssignedVar) == true && logArg)
        logArg->LogError("AddFrameName(%d, '%s') -- frame name already assigned "
                         "to frame %d; overriding\n",
                         LoadingFrame, nameArg, currentlyAssignedVar);
    if (nVar.GetLength() > 0 && nVar.ToCStr()[0] == '_')
    {
        if (nVar == "_up")
            ButtonFrameFlags |= 1;
        else if (nVar == "_down")
            ButtonFrameFlags |= 2;
        else if (nVar == "_over")
            ButtonFrameFlags |= 4;
    }
    NamedFrames.set(nVar, LoadingFrame);
}

// FUNCTION: 0x0096D530
GFxCharacter *GFxSpriteDef::CreateCharacterInstance(GFxASCharacter *arentArg, GFxResourceId idArg,
                                                    GFxMovieDefImpl *bindingImplArg)
{

    GFxSprite *siVar = new GFxSprite(this, bindingImplArg, arentArg->GetMovieRoot(), arentArg, idArg);
    return siVar;
}

// FUNCTION: 0x0096D5B0
bool GFxSprite::SetMemberRaw(GASStringContext *psc, const GASString &name, const GASValue &val,
                             const GASPropFlags &flags)
{
    if (IsStandardMember(name))
    {
        StandardMember member = GetStandardMemberConstant(name);
        if (SetStandardMember(member, val, false))
            return true;
    }
    if (!ASMovieClipObj && !CreateASObject())
        return false;
    return ASMovieClipObj->SetMemberRaw(psc, name, val, flags);
}

// FUNCTION: 0x0096CA80
GFxSprite::GFxSprite(GFxTimelineDef *defArg, GFxMovieDefImpl *defImplArg, GFxMovieRoot *prArg,
                     GFxASCharacter *parentArg, GFxResourceId idArg, bool loadedSeparatelyArg)
    : GFxASCharacter(defImplArg, parentArg, idArg), pDef(defArg), pRoot(prArg), pScale9Grid(0),
      PlayStatePriv(GFxMovie::Playing), CurrentFrame(0), Level(-1), pRootNode(0), pHitArea(0), pHitAreaHolder(0),
      pUserDataHolder(0), Flags(0), MouseStatePriv(UP)
{
    pMaskCharacter = NULL;

    if (defArg->GetResourceType() == GFxResource::RT_SpriteDef)
    {
        GFxSpriteDef *spVar = static_cast<GFxSpriteDef *>(defArg);
        SetScale9Grid(spVar->GetScale9Grid());
        Flags |= 0x40;
    }

    ASEnvironment.SetTargetOnConstruct(this);

    SetUpdateFrame(true);
    SetHasLoopedPriv(false);

    SetLockRoot(false);
    SetLoadedSeparately(loadedSeparatelyArg);

    bool importFlagVar = parentArg && !loadedSeparatelyArg && (parentArg->GetResourceMovieDef() != defImplArg);

    if (loadedSeparatelyArg || !parentArg || importFlagVar)
    {
        GFxMovieDefRootNode *nodeVar = pRoot->RootMovieDefNodes.GetFirst();

        while (!pRoot->RootMovieDefNodes.IsNull(nodeVar))
        {
            if ((nodeVar->pDefImpl == pDefImpl) && (nodeVar->ImportFlag == importFlagVar))
            {
                nodeVar->SpriteRefCount++;
                pRootNode = nodeVar;
                break;
            }
            nodeVar = nodeVar->pNext;
        }

        if (!pRootNode)
        {
            pRootNode = new GFxMovieDefRootNode(pDefImpl, importFlagVar);

            pRootNode->BytesLoaded = pDefImpl->GetBytesLoaded();
            pRootNode->LoadingFrame = importFlagVar ? 0 : pDefImpl->GetLoadingFrame();

            pRootNode->pFontManager = *new GFxFontManager(pDefImpl, prArg->pFontManagerStates);
            pRoot->RootMovieDefNodes.PushFront(pRootNode);
        }
    }

    UInt frameCountVar = pDef->GetFrameCount();

    InitActionsExecuted.resize(frameCountVar);
    memset(&InitActionsExecuted[0], 0, sizeof(InitActionsExecuted[0]) * frameCountVar);

    pProto = GetGC()->GetPrototype(GASBuiltin_MovieClip);
}

// FUNCTION: 0x0096CD90 GFxSprite::GetASEnvironment

// FUNCTION: 0x0096CDB0 GFxSprite::SetPlayState

// FUNCTION: 0x0096CDC0 GFxSprite::HasLooped

void GFx_SpriteCreateTextField(const GASFnCall &fnArg);

void GFx_SpriteCreateEmptyMovieClip(const GASFnCall &fnArg);

void GFx_SpriteAttachBitmap(const GASFnCall &fnArg);

void GFx_SpriteAttachMovie(const GASFnCall &fnArg);

static const GASNameFunction MovieClipFunctionTable[] = {{"play", &GFx_SpritePlay},
                                                         {"stop", &GFx_SpriteStop},
                                                         {"gotoAndStop", &GFx_SpriteGotoAndStop},
                                                         {"gotoAndPlay", &GFx_SpriteGotoAndPlay},
                                                         {"nextFrame", &GFx_SpriteNextFrame},
                                                         {"prevFrame", &GFx_SpritePrevFrame},
                                                         {"getBytesLoaded", &GFx_SpriteGetBytesLoaded},
                                                         {"getBytesTotal", &GFx_SpriteGetBytesTotal},

                                                         {"getBounds", &GFx_SpriteGetBounds},
                                                         {"localToGlobal", &GFx_SpriteLocalToGlobal},
                                                         {"globalToLocal", &GFx_SpriteGlobalToLocal},
                                                         {"hitTest", &GFx_SpriteHitTest},

                                                         {"attachBitmap", &GFx_SpriteAttachBitmap},
                                                         {"attachMovie", &GFx_SpriteAttachMovie},
                                                         {"duplicateMovieClip", &GFx_SpriteDuplicateMovieClip},
                                                         {"removeMovieClip", &GFx_SpriteRemoveMovieClip},
                                                         {"createEmptyMovieClip", &GFx_SpriteCreateEmptyMovieClip},
                                                         {"createTextField", &GFx_SpriteCreateTextField},

                                                         {"getDepth", &GFxASCharacter::CharacterGetDepth},
                                                         {"swapDepths", &GFxSprite::SpriteSwapDepths},
                                                         {"getNextHighestDepth", &GFx_SpriteGetNextHighestDepth},
                                                         {"getInstanceAtDepth", &GFx_SpriteGetInstanceAtDepth},

                                                         {"getSWFVersion", &GFx_SpriteGetSWFVersion},

                                                         {"startDrag", &GFx_SpriteStartDrag},
                                                         {"stopDrag", &GFx_SpriteStopDrag},

                                                         {"setMask", &GFx_SpriteSetMask},

                                                         {"loadMovie", &GFx_SpriteLoadMovie},
                                                         {"unloadMovie", &GFx_SpriteUnloadMovie},

                                                         {"loadVariables", &GFx_SpriteLoadVariables},

                                                         {"clear", &GFx_SpriteClear},
                                                         {"beginFill", &GFx_SpriteBeginFill},
                                                         {"beginGradientFill", &GFx_SpriteBeginGradientFill},
                                                         {"beginBitmapFill", &GFx_SpriteBeginBitmapFill},
                                                         {"lineGradientStyle", &GFx_SpriteLineGradientStyle},
                                                         {"endFill", &GFx_SpriteEndFill},
                                                         {"lineStyle", &GFx_SpriteLineStyle},
                                                         {"moveTo", &GFx_SpriteMoveTo},
                                                         {"lineTo", &GFx_SpriteLineTo},
                                                         {"curveTo", &GFx_SpriteCurveTo},

                                                         {0, 0}};

// FUNCTION: 0x0096CDF0 [thunk]:GFxSprite::GetObjectType`adjustor{108}'

// FUNCTION: 0x0096CE00 GFxSprite::GetLabeledFrame

// FUNCTION: 0x0096CE10 GFxSprite::GetMember

// FUNCTION: 0x0096CE30 GFxSprite::GetMemberRaw

// FUNCTION: 0x0096CE50
GFxSprite::~GFxSprite()
{

    if (GetMask())
        SetMask(NULL);
    GFxSprite *maskOwnerVar = GetMaskOwner();
    if (maskOwnerVar)
        maskOwnerVar->SetMask(NULL);

    if (pRootNode)
    {
        pRootNode->SpriteRefCount--;
        if (pRootNode->SpriteRefCount == 0)
        {
            pRoot->RootMovieDefNodes.Remove(pRootNode);
            delete pRootNode;
        }
    }

    ClearDisplayList();
    delete pScale9Grid;
    delete pUserDataHolder;
    if (pHitArea)
        pHitArea->Release();
}

// FUNCTION: 0x0096D640
void GFxSprite::SetHasButtonHandlers(bool has)
{
    GASMovieClipObject *movieClip = static_cast<GASMovieClipObject *>(CreateASObject());
    if (movieClip)
        movieClip->SetHasButtonHandlers(has);
}

// FUNCTION: 0x0096CFA0
GASObject *GFxSprite::CreateASObject()
{
    if (!ASMovieClipObj)
        ASMovieClipObj = *new GASMovieClipObject(GetGC(), this);
    return ASMovieClipObj;
}

// FUNCTION: 0x0096D010
GASObject *GFxSprite::GetASObject() const
{
    return const_cast<GFxSprite *>(this)->CreateASObject();
}

// FUNCTION: 0x0096D020 GASPrototype<GASMovieClipObject,GASEnvironment>::GASPrototype

// FUNCTION: 0x0096D130 GASPrototype<GASMovieClipObject,GASEnvironment>::GetMemberRaw

// The exe's slot 54 holds the const slot's body (0x0096D010): the same code.
GASObject *GFxSprite::GetASObject()
{
    return CreateASObject();
}

// FUNCTION: 0x0096D2F0 GASPrototype<GASMovieClipObject,GASEnvironment>::DoesImplement

// FUNCTION: 0x0096D3C0 GASPrototype<GASMovieClipObject,GASEnvironment>::AddInterface

// FUNCTION: 0x0096D660
GASMovieClipProto::GASMovieClipProto(GASStringContext *scArg, GASObject *rototypeArg,
                                     const GASFunctionRef &constructorArg)
    : GASPrototype<GASMovieClipObject>(scArg, rototypeArg, constructorArg)
{
    InitFunctionMembers(scArg, MovieClipFunctionTable, rototypeArg);
    SetMemberRaw(scArg, scArg->GetBuiltin(GASBuiltin_useHandCursor), GASValue(true),
                 GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_DontEnum);
}

// FUNCTION: 0x0096D6E0
void GFxSprite::CloneInternalData(const GFxASCharacter *srcArg)
{
    GASSERT(srcArg);
    GFxASCharacter::CloneInternalData(srcArg);
    if (srcArg->IsSprite())
    {
        const GFxSprite *pSrcSpriteVar = srcArg->ToSprite();
        if (pSrcSpriteVar->ActsAsButton())
            SetHasButtonHandlers(true);
    }
    SetDirtyFlag();
}

// FUNCTION: 0x0096E210
void GFx_SpriteAttachMovie(const GASFnCall &fnArg)
{
    fnArg.Result->SetUndefined();
    GPtr<GFxSprite> spriteVar = GFx_SpriteGetTarget(fnArg);
    if (!spriteVar || fnArg.NArgs < 3)
        return;

    GASString sa0Var(fnArg.Arg(0).ToString(fnArg.Env));

    GFxResourceBindData resBindDataVar;
    if (!spriteVar->GetResourceMovieDef()->GetExportedResource(&resBindDataVar, sa0Var.ToCStr()))
    {
        spriteVar->LogScriptWarning("Error: %s.attachMovie() failed - export name \"%s\" is not found.\n",
                                    spriteVar->GetName().ToCStr(), sa0Var.ToCStr());
        return;
    }

    GASSERT(resBindDataVar.pResource.GetPtr() != 0);
    if (!(resBindDataVar.pResource->GetResourceType() & GFxResource::RT_CharacterDef_Bit))
    {
        spriteVar->LogScriptWarning("Error: %s.attachMovie() failed - \"%s\" is not a movieclip.\n",
                                    spriteVar->GetName().ToCStr(), sa0Var.ToCStr());
        return;
    }

    GFxCharacterCreateInfo ccinfoVar;
    ccinfoVar.pCharDef = static_cast<GFxCharacterDef *>(resBindDataVar.pResource.GetPtr());
    ccinfoVar.pBindDefImpl = resBindDataVar.pBinding->GetOwnerDefImpl();

    GTL::garray<GFxSwfEvent *> dummyEventHandlersVar;
    GFxCharPosInfo osVar(ccinfoVar.pCharDef->GetId(), ((SInt)fnArg.Arg(2).ToNumber(fnArg.Env)) + 16384, 1,
                         GRenderer::Cxform::Identity, 1, GRenderer::Matrix::Identity);

    if ((osVar.Depth < 0) || (osVar.Depth > (2130690045 + 16384)))
    {
        spriteVar->LogScriptWarning("Error: %s.attachMovie(\"%s\") failed - depth (%d) must be >= 0\n",
                                    spriteVar->GetName().ToCStr(), sa0Var.ToCStr(), osVar.Depth);
        return;
    }

    GPtr<GFxCharacter> newChVar = spriteVar->AddDisplayObject(
        osVar, fnArg.Arg(1).ToString(fnArg.Env), dummyEventHandlersVar,
        (fnArg.NArgs == 4) ? fnArg.Arg(3).ToObjectInterface(fnArg.Env) : 0, true, GFC_MAX_UINT, false, &ccinfoVar);

    if (spriteVar->GetVersion() >= 6)
    {
        GFxASCharacter *spriteChVar = newChVar->ToASCharacter();
        GASSERT(spriteChVar != 0);
        fnArg.Result->SetAsCharacter(spriteChVar);
    }
}

// FUNCTION: 0x0096E500
void GFx_SpriteAttachBitmap(const GASFnCall &fnArg)
{
    fnArg.Result->SetUndefined();
    GPtr<GFxSprite> spriteVar = GFx_SpriteGetTarget(fnArg);
    if (!spriteVar || fnArg.NArgs < 2)
        return;
    if (spriteVar->GetVersion() < 8)
        return;

    GPtr<GASObject> objVar = fnArg.Arg(0).ToObject(fnArg.Env);
    if (!objVar || objVar->GetObjectType() != GASObject::Object_BitmapData)
    {
        spriteVar->LogScriptWarning("Error: %s.attachBitmap() failed - the argument is not a BitmapData.\n",
                                    spriteVar->GetName().ToCStr());
        return;
    }

    GASBitmapData *bmpDataVar = static_cast<GASBitmapData *>(objVar.GetPtr());
    GFxImageResource *imageResVar = bmpDataVar->GetImage();
    if (!imageResVar)
    {
        spriteVar->LogScriptWarning("Error: %s.attachBitmap() failed - no image set in BitmapData.\n",
                                    spriteVar->GetName().ToCStr());
        return;
    }

    GFxCharPosInfo osVar = GFxCharPosInfo(GFxResourceId(GFxCharacterDef::CharId_ImageMovieDef_ShapeDef),
                                          ((SInt)fnArg.Arg(1).ToNumber(fnArg.Env)) + 16384, 1,
                                          GRenderer::Cxform::Identity, 1, GRenderer::Matrix::Identity);

    if ((osVar.Depth < 0) || (osVar.Depth > (2130690045 + 16384)))
    {
        spriteVar->LogScriptWarning("Error: %s.attachBitmap() failed - depth (%d) must be >= 0\n",
                                    spriteVar->GetName().ToCStr(), osVar.Depth);
        return;
    }

    bool smoothingVar = (fnArg.NArgs >= 4) ? fnArg.Arg(3).ToBool(fnArg.Env) : false;
    GFxMovieRoot *mrootVar = fnArg.Env->GetMovieRoot();
    GPtr<GFxMovieDefImpl> imageMovieDefVar = *mrootVar->CreateImageMovieDef(imageResVar, smoothingVar, "");

    if (imageMovieDefVar)
    {

        GPtr<GFxSprite> childSpriteVar =
            *new GFxSprite(imageMovieDefVar->GetDataDef(), imageMovieDefVar, mrootVar, spriteVar,
                           GFxResourceId(GFxCharacterDef::CharId_EmptyMovieClip), true);

        if (childSpriteVar)
        {

            SInt depthVar = 1;
            GFxCharPosInfo locposVar = GFxCharPosInfo(GFxResourceId(GFxCharacterDef::CharId_ImageMovieDef_ShapeDef),
                                                      depthVar, 0, GRenderer::Cxform(), 1, GRenderer::Matrix());

            GASString emptyNameVar(fnArg.Env->GetBuiltin(GASBuiltin_empty_));
            GTL::garray<GFxSwfEvent *> emptyEventsVar;

            childSpriteVar->AddDisplayObject(locposVar, emptyNameVar, emptyEventsVar, 0, 1);
            spriteVar->ReplaceDisplayObject(osVar, childSpriteVar, emptyNameVar);
        }
    }
}

// FUNCTION: 0x0096E820
void GFx_SpriteCreateEmptyMovieClip(const GASFnCall &fnArg)
{
    fnArg.Result->SetUndefined();
    GPtr<GFxSprite> spriteVar = GFx_SpriteGetTarget(fnArg);
    if (!spriteVar || fnArg.NArgs < 2)
        return;

    GTL::garray<GFxSwfEvent *> dummyEventHandlersVar;
    GFxCharPosInfo osVar = GFxCharPosInfo(GFxResourceId(GFxCharacterDef::CharId_EmptyMovieClip),
                                          ((SInt)fnArg.Arg(1).ToNumber(fnArg.Env)) + 16384, 1,
                                          GRenderer::Cxform::Identity, 1, GRenderer::Matrix::Identity);

    if ((osVar.Depth < 0) || (osVar.Depth > (2130690045 + 16384)))
        return;

    GPtr<GFxCharacter> newChVar =
        spriteVar->AddDisplayObject(osVar, fnArg.Arg(0).ToString(fnArg.Env), dummyEventHandlersVar, 0, true);

    GFxASCharacter *spriteChVar = newChVar->ToASCharacter();
    GASSERT(spriteChVar != 0);
    fnArg.Result->SetAsCharacter(spriteChVar);
}

// FUNCTION: 0x0096E980
void GFx_SpriteCreateTextField(const GASFnCall &fnArg)
{
    fnArg.Result->SetUndefined();
    GPtr<GFxSprite> spriteVar = GFx_SpriteGetTarget(fnArg);
    if (!spriteVar || fnArg.NArgs < 6)
        return;

    GTL::garray<GFxSwfEvent *> dummyEventHandlersVar;
    GFxCharPosInfo osVar = GFxCharPosInfo(GFxResourceId(GFxCharacterDef::CharId_EmptyTextField),
                                          ((SInt)fnArg.Arg(1).ToNumber(fnArg.Env)) + 16384, 1,
                                          GRenderer::Cxform::Identity, 1, GRenderer::Matrix::Identity);

    if ((osVar.Depth < 0) || (osVar.Depth > (2130690045 + 16384)))
        return;

    GPtr<GFxCharacter> newChVar =
        spriteVar->AddDisplayObject(osVar, fnArg.Arg(0).ToString(fnArg.Env), dummyEventHandlersVar, 0, true);

    GFxASCharacter *textChVar = newChVar->ToASCharacter();
    GASSERT(textChVar != 0);
    textChVar->SetStandardMember(GFxSprite::M_x, fnArg.Arg(2), false);
    textChVar->SetStandardMember(GFxSprite::M_y, fnArg.Arg(3), false);
    textChVar->SetStandardMember(GFxSprite::M_width, fnArg.Arg(4), false);
    textChVar->SetStandardMember(GFxSprite::M_height, fnArg.Arg(5), false);
    fnArg.Result->SetAsCharacter(textChVar);
}
