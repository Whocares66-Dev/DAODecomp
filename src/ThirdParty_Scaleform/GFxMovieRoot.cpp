// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
// The movie root object of GFx 2.2.61 (exe 0x0094D0E0..0x0095BA50), functions in exe order: GFxMovieRoot with the
// load queue and its tasks, the mouse and input-event state, the place/remove-object and background-color tags, and
// the header-inline COMDATs the object emits first.
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxTimers.h"
#include "gfx/GFxCharacter.h"

template <> inline GWeakPtr<GFxASCharacter>::operator GPtr<GFxASCharacter>()
{
    CheckProxy();
    return GPtr<GFxASCharacter>(pObject);
}

#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxIMEManager.h"
#include "gfx/GFxLoadVars.h"
#include "gfx/GFxSelection.h"
#include "gfx/Text/GFxTextCore.h"
#include "gfx/GASStyleSheetProto.h"
#include "gfx/GFxStage.h"
#include "gfx/GFile.h"
#include <math.h>
#include <stdlib.h>
#include <float.h>
#include "gfx/GFxEditTextCharacter.h"
#include "gfx/GArray.h"
#include "gfx/GMemory.h"
#include "gfx/GStd.h"
#include "gfx/GTimer.h"
#include <new>
#include "gfx/GFxMouse.h"
#include <limits.h>
#include "gfx/GTLTypes.h"
#include "gfx/GFxASString.h"
#include "gfx/GRefCount.h"
#include "gfx/GFxAction.h"
#include "GFxFontManagerStates.h"
#include "gfx/GFxFunction.h"
#include "gfx/GFxObjectProto.h"

template <>
inline __declspec(noinline) void GTL::ghash_set<GFxSharedStateImpl::StatePtr,
                                                GFxSharedStateImpl::StatePtrHashOp>::check_expand()
{
    if (pTable == NULL)
    {
        set_raw_capacity(GFC_HASH_MIN_SIZE);
    }
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
    {
        set_raw_capacity((pTable->SizeMask + 1) * 2);
    }
}

bool FUN_0090C600(GFxString *path);

typedef GTL::ghash<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor>::container GFxEventHandlerSet;

// The exe calls check_expand out of line here (0x0097F560, defined in GFxASCharacter.cpp).
template <> void GFxEventHandlerSet::check_expand();

#include "gfx/GFxConstShapeWithStyles.h"
#include "gfx/GCompoundShape.h"
#include "gfx/GFxMesh.h"
#include "gfx/GFxRenderConfig.h"

void __cdecl FUN_0094D0E0(void *);

#include "gfx/GFxShapeWithStyles.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxMovieClipLoader.h"
#include "gfx/GFxLoaderImpl.h"
#include "GFxLoadXMLTask.h"
#include "GFxLoadCSSTask.h"
#include "gfx/GFxIMEImm32Dll.h"
#include "gfx/GFxTagLoaders.h"
#include "stddef.h"
#include "gfx/GFxFontManager.h"
#include "GFxURLBuilder.h"
#include "gfx/GFxInputEventsQueue.h"

#include "gfx/GFxButton.h"

extern "C" void _ReadWriteBarrier(void);

#include "gfx/GFxStream.h"
#include "gfx/GFxShapeCharacterDef.h"

// Shared with every constant-zero virtual (0x004137B0).
UInt GFxShapeCharacterDef::GetVersion() const
{
    return 0;
}

// Destroys the entries and frees their array and its storage.
// From src/ThirdParty_Scaleform/0x0094D0E0_FUN_0094D0E0.cpp
// FUNCTION: 0x0094D0E0
void FUN_0094D0E0(void *arrayArg)
{
    GTL::garray<void *> **array = static_cast<GTL::garray<void *> **>(arrayArg);
    if (*array)
    {
        unsigned count = (*array)->size();
        for (unsigned i = 0; i < count; ++i)
        {
            void *entry = (**array)[i];
            if (entry)
            {
                typedef void(__thiscall * Destroy)(void *, unsigned);
                (*(Destroy **)entry)[0](entry, 1);
            }
        }
        (*array)->clear();
        GTL::garray<void *> *p = *array;
        if (p)
        {
            p->~garray();
            GMemory::Free(p);
        }
        *array = 0;
    }
}

// FUNCTION: 0x0094D180
GFxConstShapeWithStyles::~GFxConstShapeWithStyles()
{
    FUN_0094D0E0(&pCachedMeshesS9g);
    for (UInt i = 0; i < FillStylesNum; ++i)
        pFillStyles[i].~GFxFillStyle();
    GMemory::Free(pFillStyles);
    for (UInt i = 0; i < LineStylesNum; ++i)
        pLineStyles[i].~GFxLineStyle();
    GMemory::Free(pLineStyles);
}

// FUNCTION: 0x0094D200
GFxShapeWithStyles::~GFxShapeWithStyles()
{
    FUN_0094D0E0(&pCachedMeshesS9g);
}

// FUNCTION: 0x0094D260 GFxConstShapeWithStyles::`scalar deleting destructor'

// FUNCTION: 0x0094D280 GFxShapeWithStyles::`scalar deleting destructor'

// FUNCTION: 0x0094D2A0 GFxASCharacter::SetNoAdvanceLocalFlag

// FUNCTION: 0x0094D2C0 GFxIMEImm32Dll::GFxIMEImm32Dll

// FUNCTION: 0x0094D360 GFxMovieRoot::ReturnValueHolder::PreAllocateBuffer

// FUNCTION: 0x0094D3A0 GFxMovieRoot::StickyVarNode::StickyVarNode

// FUNCTION: 0x0094D3D0
GFxLoadQueueEntryMT::GFxLoadQueueEntryMT(GFxLoadQueueEntry *pqueueEntry, GFxMovieRoot *pmovieRoot)
{
    pNext = 0;
    pPrev = 0;
    pMovieRoot = pmovieRoot;
    pQueueEntry = pqueueEntry;
}

// Resolves a target path through the level-0 movie's AS environment.
// From src/ThirdParty_Scaleform/0x0094D400_FUN_0094D400.cpp
// FUNCTION: 0x0094D400
GFxASCharacter *GFxMovieRoot::FindTarget(const GASString &path) const
{
    if (!pLevel0Movie)
        return 0;
    return pLevel0Movie->GetASEnvironment()->FindTarget(path, 0);
}

// FUNCTION: 0x0094D430
SInt GFxMovieRoot::ParseLevelName(const char *s, const char **end, bool sensitive)
{
    if (*s >= '0' && *s <= '9')
    {
        const char *original = s;
        s = 0;
        long value = strtol(original, const_cast<char **>(&s), 10);
        *end = s;
        return value;
    }
    if (*s == '_')
    {
        if (sensitive)
        {
            if (s[1] != 'l' || s[2] != 'e' || s[3] != 'v' || s[4] != 'e' || s[5] != 'l')
                return -1;
        }
        else
        {
            if ((s[1] != 'l' && s[1] != 'L') || (s[2] != 'e' && s[2] != 'E') || (s[3] != 'v' && s[3] != 'V') ||
                (s[4] != 'e' && s[4] != 'E') || (s[5] != 'l' && s[5] != 'L'))
                return -1;
        }
        const char *digits = s + 6;
        if (s[6] >= '0' && s[6] <= '9')
        {
            char *p = 0;
            long value = strtol(digits, &p, 10);
            *end = p;
            return value;
        }
    }
    return -1;
}

// FUNCTION: 0x0094D510
void GFxMovieRoot::AddLoadQueueEntry(GFxLoadQueueEntry *pentry)
{
    if (!pLoadQueueHead)
    {
        pLoadQueueHead = pentry;
        return;
    }
    GFxLoadQueueEntry *pnode = pLoadQueueHead;
    while (pnode->pNext)
        pnode = pnode->pNext;
    pnode->pNext = pentry;
}

// Moves the onLoad queues into the frame queue at its insertion point.
// FUNCTION: 0x0094D540
void GFxMovieRoot::ActionQueueType::FlushOnLoadQueues()
{
    if (Entries[AP_ClipEventLoad].pActionRoot || Entries[AP_Load].pActionRoot)
    {
        ActionQueueEntry &frameQueue = Entries[AP_Frame];
        if (Entries[AP_ClipEventLoad].pActionRoot)
        {

            if (!frameQueue.pInsertEntry)
            {
                Entries[AP_ClipEventLoad].pLastEntry->pNextEntry = frameQueue.pActionRoot;
                frameQueue.pActionRoot = Entries[AP_ClipEventLoad].pActionRoot;
            }
            else
            {
                Entries[AP_ClipEventLoad].pLastEntry->pNextEntry = frameQueue.pInsertEntry->pNextEntry;
                frameQueue.pInsertEntry->pNextEntry = Entries[AP_ClipEventLoad].pActionRoot;
            }
            frameQueue.pInsertEntry = Entries[AP_ClipEventLoad].pLastEntry;
            Entries[AP_ClipEventLoad].Reset();
        }
        if (Entries[AP_Load].pActionRoot)
        {

            if (!frameQueue.pInsertEntry)
            {
                Entries[AP_Load].pLastEntry->pNextEntry = frameQueue.pActionRoot;
                frameQueue.pActionRoot = Entries[AP_Load].pActionRoot;
            }
            else
            {
                Entries[AP_Load].pLastEntry->pNextEntry = frameQueue.pInsertEntry->pNextEntry;
                frameQueue.pInsertEntry->pNextEntry = Entries[AP_Load].pActionRoot;
            }
            frameQueue.pInsertEntry = Entries[AP_Load].pLastEntry;
            Entries[AP_Load].Reset();
        }
    }
}

// FUNCTION: 0x0094D5E0
UInt GFxMovieRoot::ActionQueueType::StartNewSession(UInt *previous)
{
    if (previous)
        *previous = CurrentSessionId;
    ++LastSessionId;
    CurrentSessionId = LastSessionId;
    return CurrentSessionId;
}

// FUNCTION: 0x0094D600
GFxMovieRoot::ActionQueueIterator::ActionQueueIterator(ActionQueueType *queue)
{
    pActionQueue = queue;
    ModId = 0;
    CurrentPrio = 0;
    pLastEntry = 0;
}

// FUNCTION: 0x0094D620
void GFxMovieRoot::GetViewport(GViewport *viewport) const
{
    *viewport = Viewport;
}

// FUNCTION: 0x0094D640
void GFxMovieRoot::SetViewScaleMode(ScaleModeType scaleMode)
{
    ViewScaleMode = scaleMode;
    SetViewport(Viewport);
}

// FUNCTION: 0x0094D660
void GFxMovieRoot::SetViewAlignment(AlignType alignment)
{
    ViewAlignment = alignment;
    SetViewport(Viewport);
}

// Finds the character at pathToObject and makes it call callback(userPtr) when it is displayed.
// From src/ThirdParty_Scaleform/0x0094D680_FUN_0094D680.cpp
// FUNCTION: 0x0094D680
bool GFxMovieRoot::AttachDisplayCallback(const char *pathToObject, void (*callback)(void *userPtr), void *userPtr)
{
    if (!pLevel0Movie)
        return false;
    GASEnvironment *penv = pLevel0Movie->GetASEnvironment();
    GASValue val;
    if (penv->GetVariable(penv->CreateString(pathToObject), &val))
    {
        GFxASCharacter *pchar = val.ToASCharacter(penv);
        if (pchar)
        {
            pchar->SetDisplayCallback(callback, userPtr);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x0094D750
UInt GFxMovieRoot::GetCurrentFrame() const
{
    return pLevel0Movie ? pLevel0Movie->GetCurrentFrame() : 0;
}

// FUNCTION: 0x0094D770
bool GFxMovieRoot::HasLooped() const
{
    return pLevel0Movie ? pLevel0Movie->HasLooped() : 0;
}

// FUNCTION: 0x0094D790
void GFxMovieRoot::GotoFrame(UInt frame)
{
    if (pLevel0Movie)
        pLevel0Movie->GotoFrame(frame);
}

// FUNCTION: 0x0094D7B0
void GFxMovieRoot::SetPlayState(PlayState state)
{
    if (pLevel0Movie)
        pLevel0Movie->SetPlayState(state);
}

// FUNCTION: 0x0094D7D0
GFxMovie::PlayState GFxMovieRoot::GetPlayState() const
{
    if (!pLevel0Movie)
        return Stopped;
    return pLevel0Movie->GetPlayState();
}

// FUNCTION: 0x0094D7F0
void GFxMovieRoot::SetVisible(bool visible)
{
    if (pLevel0Movie)
        pLevel0Movie->SetVisible(visible);
}

// FUNCTION: 0x0094D810
bool GFxMovieRoot::GetVisible() const
{
    return pLevel0Movie ? pLevel0Movie->GetVisible() : 0;
}

// FUNCTION: 0x0094D830
bool GFxMovieRoot::IsAvailable(const char *name) const
{
    if (!pLevel0Movie)
        return false;

    GASEnvironment *env = pLevel0Movie->GetASEnvironment();
    GASString path = env->CreateString(name);
    return env->IsAvailable(path);
}

// FUNCTION: 0x0094D8A0
void GFxMovieRoot::SetIMECandidateListStyle(const GFxIMECandidateListStyle &st)
{
    if (!pIMECandidateListStyle)
        pIMECandidateListStyle = new GFxIMECandidateListStyle(st);
    else
        *pIMECandidateListStyle = st;
}

// FUNCTION: 0x0094D900
void GFxMovieRoot::GetIMECandidateListStyle(GFxIMECandidateListStyle *pst) const
{
    if (pIMECandidateListStyle)
        *pst = *pIMECandidateListStyle;
    else
        *pst = GFxIMECandidateListStyle();
}

// FUNCTION: 0x0094D930
bool GFxMovieRoot::GetDirtyFlag(bool clear)
{
    bool dirty = DirtyFlag;
    if (clear)
        DirtyFlag = false;
    return dirty;
}

// From src/ThirdParty_Scaleform/0x0094D950_FUN_0094D950.cpp
// FUNCTION: 0x0094D950
void GFxPlaceObject2::ExecuteWithPos(const GFxCharPosInfo &pos, GFxSprite *m, UInt createFrame)
{
    switch (PlaceType)
    {
    case Place_Add: {
        GASEnvironment *penv = m->GetASEnvironment();
        GASString name = !Name ? penv->GetBuiltin(GASBuiltin_empty_) : penv->CreateString(Name);
        m->AddDisplayObject(pos, name, EventHandlers, 0, TagType != GFxTag_PlaceObject, createFrame, true);
        break;
    }
    case Place_Move:
        m->MoveDisplayObject(pos);
        break;
    case Place_Replace: {
        GASEnvironment *penv = m->GetASEnvironment();
        GASString name = !Name ? penv->GetBuiltin(GASBuiltin_empty_) : penv->CreateString(Name);
        m->ReplaceDisplayObject(pos, name);
        break;
    }
    }
}

// FUNCTION: 0x0094DAB0
GASExecuteTag::DepthResId GFxPlaceObject2::GetPlaceObject2_DepthId() const
{
    return DepthResId(GFxResourceId(), Pos.Depth);
}

// The old RemoveObject tag also names the character; RemoveObject2 has only the depth.
// FUNCTION: 0x0094DAD0
void GFxRemoveObject2::Read(GFxLoadProcess *p, GFxTagType tagType)
{
    if (tagType == GFxTag_RemoveObject)
        Id = GFxResourceId(p->ReadU16());
    Depth = p->ReadU16();
}

// FUNCTION: 0x0094DB70
void GFxRemoveObject2::Execute(GFxSprite *m)
{
    m->RemoveDisplayObject(Depth, Id);
}

// FUNCTION: 0x0094DB90
GFxInputEventsQueue::Entry *GFxInputEventsQueue::Append()
{
    if (Count == 100)
    {
        ++First;
        Count = 99;
        if (First == 100)
            First = 0;
    }
    UInt index = First + Count;
    if (index >= 100)
        index -= 100;
    ++Count;
    return &Entries[index];
}

// FUNCTION: 0x0094DBF0
void GFxInputEventsQueue::PushMouseMove(UInt index, const GPointF &pos)
{
    if (index < 4)
    {
        PendingMouseMask |= 1 << index;
        PendingMousePos[index].x = pos.x;
        PendingMousePos[index].y = pos.y;
    }
}

// FUNCTION: 0x0094DC30
void GFxInputEventsQueue::PushMouseButtons(UInt index, const GPointF &pos, UInt16 buttons, UInt8 flags)
{
    if (pos.x != GFC_MIN_FLOAT)
        PendingMouseMask &= ~(1u << index);

    Entry *entry = Append();
    static_cast<volatile Entry *>(entry)->Type = 0;
    static_cast<volatile Entry *>(entry)->Mouse.Index = UInt8(index);
    entry->Mouse.X = pos.x;
    entry->Mouse.Y = pos.y;
    entry->Mouse.Buttons = buttons;
    entry->Mouse.Flags = flags;
}

// FUNCTION: 0x0094DC90
void GFxInputEventsQueue::PushMouseWheel(SInt index, const GPointF &pos, SInt wheel)
{
    if (pos.x != GFC_MIN_FLOAT)
        PendingMouseMask &= ~(1 << index);

    Entry *entry = Append();
    entry->Type = 0;
    static_cast<volatile Entry *>(entry)->Mouse.Index = UInt8(index);
    entry->Mouse.X = pos.x;
    entry->Mouse.Y = pos.y;
    entry->Mouse.Wheel = wheel;
    entry->Mouse.Buttons = 0;
    entry->Mouse.Flags = 0x20;
}

// FUNCTION: 0x0094DCF0
void GFxInputEventsQueue::PushKey(UInt16 key, UInt8 ascii, UInt character, UInt8 down, GFxSpecialKeysState flags)
{
    volatile Entry *entry = Append();
    entry->Type = 1;
    entry->Key.KeyCode = key;
    entry->Key.AsciiCode = ascii;
    entry->Key.CharCode = character;
    entry->Key.Flags = flags.States;
    entry->Key.Down = down;
}

// FUNCTION: 0x0094DD30
GFxInputEventsQueue::Entry *GFxInputEventsQueue::Pop()
{
    if (Count == 0)
    {
        UInt i = 0;
        UInt mask = 1;
        const char *pos = reinterpret_cast<const char *>(&PendingMousePos) + offsetof(GPointF, y);
        do
        {
            if (PendingMouseMask & mask)
            {
                Entry *entry = Append();
                entry->Type = 0;
                entry->Mouse.Index = UInt8(i);
                entry->Mouse.X = *reinterpret_cast<const Float *>(pos - offsetof(GPointF, y));
                entry->Mouse.Y = *reinterpret_cast<const Float *>(pos);
                entry->Mouse.Buttons = 0;
                entry->Mouse.Flags = 0x40;
                PendingMouseMask &= ~mask;
            }
            ++i;
            pos += sizeof(GPointF);
            mask <<= 1;
        } while (i < 4);
        if (Count == 0)
            return 0;
    }
    UInt index = First++;
    --Count;
    if (First == 100)
        First = 0;
    return &Entries[index];
}

// FUNCTION: 0x0094DDD0 GFxCharacter::GetLevelMatrix

struct GFxState1B : public GFxState
{
    virtual void v1();
    virtual void v2();
    virtual void Init(GASGlobalContext *pglobalContext, GASStringContext *psc);
};

// FUNCTION: 0x0094DDF0 [thunk]:GFxFontManagerStates::`vector deleting destructor'

GFxFontManagerStates::GFxFontManagerStates()
{
}

// The compiler-generated destructor is 0x0094DE00 (called by the deleting
// destructors 0x0094F260 and 0x0094DDF0): four of the states, last first, then
// the bases.
// FUNCTION: 0x0094DE00 GFxFontManagerStates::~GFxFontManagerStates

// FUNCTION: 0x0094DE70
void GFxInputEventsQueue::PushKeyDown(UInt16 key, UInt8 ascii, GFxSpecialKeysState flags)
{
    PushKey(key, ascii, 0, 1, flags);
}

// FUNCTION: 0x0094DE90
void GFxInputEventsQueue::PushKeyUp(UInt16 key, UInt8 ascii, GFxSpecialKeysState flags)
{
    PushKey(key, ascii, 0, 0, flags);
}

// From src/ThirdParty_Scaleform/0x0094DEB0_FUN_0094DEB0.cpp
// FUNCTION: 0x0094DEB0
void GFxInputEventsQueue::PushCharacter(UInt character)
{
    PushKey(0, 0, character, 1, 0);
}

#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x0094DED0
static GFxString GFx_MakeGfxUrl(const GFxString &url)
{
    GFxString res;
    if (url.GetSize() > 4 && GFxString::CompareNoCase(url.ToCStr() + url.GetSize() - 4, ".swf") == 0)
    {
        res = url;
        res.Resize(res.GetSize() - 4);
        res += ".gfx";
    }
    return res;
}

// FUNCTION: 0x0094DF30
GFxLoadVarsTask::GFxLoadVarsTask(GFxLoadStates *pls, const GFxString &level0Path, const GFxString &url)
    : GFxTask(Id_MovieDataLoad), pLoadStates(pls), Level0Path(level0Path), Url(url), FileLen(0), Done(0),
      Succeeded(false)
{
}

// FUNCTION: 0x0094DFB0 GFxLoadVarsTask::~GFxLoadVarsTask
// FUNCTION: 0x0094F7A0 GFxLoadVarsTask::`scalar deleting destructor'

struct GFxSharedStateBagView
{
    char pad0[0x10];
    GFxSharedState bag;
};

// From src/ThirdParty_Scaleform/0x0094E020_FUN_0094E020.cpp
// FUNCTION: 0x0094E020
void GFxMovieRoot::InitExtensions()
{
    GASStringContext sc;
    sc.pContext = pGlobalContext;
    GFxSharedState *a = &reinterpret_cast<GFxSharedStateBagView *>(pSharedState.GetPtr())->bag;
    sc.SWFVersion = 8;
    GFxState1B *pstate = static_cast<GFxState1B *>(a->GetStateAddRef(static_cast<GFxState::StateType>(0x1B)));
    if (pstate)
    {
        pstate->Init(pGlobalContext, &sc);
        pstate->Release();
    }
}

// FUNCTION: 0x0094E080
GFxSprite *GFxMovieRoot::GetLevelMovie(SInt level) const
{
    for (UPInt i = 0; i < MovieLevels.size(); i++)
    {
        if (MovieLevels[i].Level == level)
            return MovieLevels[i].pSprite;
    }
    return 0;
}

// FUNCTION: 0x0094E0C0
GASString GFxMovieRoot::CreateNewInstanceName()
{
    unsigned number = ++InstanceNameCount;
    char name[48] = {0};
    gfc_sprintf(name, sizeof(name), "instance%u", number);
    return pGlobalContext->CreateString(name);
}

/// Builds a movie definition around one image so it can be shown like a
// loaded movie; makes its own load states when none are passed.
// FUNCTION: 0x0094E140
GFxMovieDefImpl *GFxMovieRoot::CreateImageMovieDef(GFxImageResource *pimageResource, bool bilinear, const char *purl,
                                                   GFxLoadStates *pls)
{
    GFxMovieDefImpl *pdefImpl = 0;
    GPtr<GFxLoadStates> plsRef;
    if (!pls)
    {
        plsRef = *new GFxLoadStates(pLevel0Def->pLoaderImpl, pSharedState);
        pls = plsRef;
    }
    if (pimageResource)
    {
        GFxResourceKey key = GFxMovieDataDef::CreateMovieFileKey(purl, 0, 0, 0, 0);
        GPtr<GFxMovieDataDef> pdataDef = *new GFxMovieDataDef(key, GFxMovieDataDef::MT_Image, purl);
        if (!pdataDef)
            return pdefImpl;
        pdataDef->InitImageFileMovieDef(0, pimageResource, bilinear);
        pls->SetRelativePathForDataDef(pdataDef);
        pdefImpl =
            new GFxMovieDefImpl(pdataDef, pls->GetBindStates(), pls->pLoaderImpl, 0, pSharedState->GetDelegate(), true);
    }
    return pdefImpl;
}

// Processes an XML load queue entry and dispatches the loaded data to its AS object.
// From src/ThirdParty_Scaleform/0x0094E2A0_FUN_0094E2A0.cpp
// FUNCTION: 0x0094E2A0
void GFxMovieRoot::ProcessLoadXML(GFxLoadQueueEntry *pentry, GFxLoadStates *pls, const GFxString &level0Path)
{
    if (pentry->URL.GetLength())
    {
        GFxURLBuilder::LocationInfo loc(GFxURLBuilder::File_LoadXML, pentry->URL, level0Path);
        GFxString fileName;
        pls->BuildURL(&fileName, loc);
        static_cast<GFxASCSSFileLoader *>(pentry->XMLHolder.Loader.GetPtr())
            ->Load(fileName.ToCStr(), pls->GetFileOpener());
        GASEnvironment *penv = pLevel0Movie->GetASEnvironment();
        static_cast<GFxASCSSFileLoader *>(pentry->XMLHolder.Loader.GetPtr())
            ->Init(penv, pentry->XMLHolder.ASObj.ToObject(penv));
    }
}

// Processes a CSS load queue entry and dispatches the loaded data to its AS object.
// From src/ThirdParty_Scaleform/0x0094E3B0_FUN_0094E3B0.cpp
// FUNCTION: 0x0094E3B0
void GFxMovieRoot::ProcessLoadCSS(GFxLoadQueueEntry *pentry, GFxLoadStates *pls, const GFxString &level0Path)
{
    if (pentry->URL.GetLength())
    {
        GFxURLBuilder::LocationInfo loc(GFxURLBuilder::File_LoadCSS, pentry->URL, level0Path);
        GFxString fileName;
        pls->BuildURL(&fileName, loc);
        static_cast<GFxASCSSFileLoader *>(pentry->CSSHolder.Loader.GetPtr())
            ->Load(fileName.ToCStr(), pls->GetFileOpener());
        GASEnvironment *penv = pLevel0Movie->GetASEnvironment();
        static_cast<GFxASCSSFileLoader *>(pentry->CSSHolder.Loader.GetPtr())
            ->Init(penv, pentry->CSSHolder.ASObj.ToObject(penv));
    }
}

// FUNCTION: 0x0094E4C0
bool GFxMovieRoot::GetLevel0Path(GFxString *path) const
{
    if (!pLevel0Movie)
    {
        path->Clear();
        return false;
    }

    const GFxMovieDef *def = pLevel0Def;
    *path = def->GetFileURL();
    if (!FUN_0090C600(path))
    {
        path->Clear();
        return false;
    }
    return true;
}

// FUNCTION: 0x0094E510
GFxMovieRoot::ActionQueueType::ActionQueueType()
{
    LastSessionId = 0;
    ModId = 1;
    pFreeEntry = 0;
    CurrentSessionId = ++LastSessionId;
    FreeEntriesCount = 0;
}

// FUNCTION: 0x0094E570
GFxMovieRoot::ActionEntry *GFxMovieRoot::ActionQueueType::FindEntry(Priority prio, const ActionEntry &entry)
{
    ActionEntry *pentry = Entries[prio].pActionRoot;
    while (pentry)
    {
        if (*pentry == entry)
            return pentry;
        pentry = pentry->pNextEntry;
    }
    return 0;
}

// FUNCTION: 0x0094E5F0
void GFxMovieRoot::ActionEntry::Execute(GFxMovieRoot *proot) const
{
    if (!pCharacter)
        return;
    GPtr<GFxASCharacter> target = pCharacter->ResolveCharacter(proot);
    if (!target)
        return;
    switch (Type)
    {
    case Entry_Buffer:
        target->ExecuteBuffer(pActionBuffer);
        break;
    case Entry_Event:
        target->ExecuteEvent(EventId);
        break;
    case Entry_Function:
        target->ExecuteFunction(Function, FunctionParams);
        break;
    case Entry_CFunction:
        target->ExecuteCFunction(CFunction, FunctionParams);
        break;
    }
}

// FUNCTION: 0x0094E6D0
GFxASCharacter *GFxMovieRoot::GetTopMostEntity(const GPointF &point, bool testAll, const GFxASCharacter *ignore)
{
    GFxASCharacter *result = 0;
    for (int i = (int)TopmostLevelCharacters.size() - 1; i >= 0; --i)
    {
        result = TopmostLevelCharacters[i]->GetTopMostMouseEntity(point, testAll, ignore);
        if (result)
            return result;
    }
    for (int i = (int)MovieLevels.size(); i > 0; --i)
    {
        GFxCharacter *character = MovieLevels[i - 1].pSprite;
        result = character->GetTopMostMouseEntity(point, testAll, ignore);
        if (result)
            break;
    }
    return result;
}

// FUNCTION: 0x0094E750
void GFxMovieRoot::ClearIntervalTimer(int id)
{
    for (UPInt i = 0; i < IntervalTimers.size(); ++i)
        if (IntervalTimers[i] && IntervalTimers[i]->GetId() == id)
        {
            IntervalTimers[i]->Clear();
            return;
        }
}

// FUNCTION: 0x0094E7A0
void GFxMovieRoot::GFxValue2ASValue(const GFxValue &input, GASValue *output) const
{
    switch (input.GetType())
    {
    case GFxValue::VT_Undefined:
        output->SetUndefined();
        break;
    case GFxValue::VT_Boolean:
        output->SetBool(input.GetBool());
        break;
    case GFxValue::VT_Null:
        output->SetNull();
        break;
    case GFxValue::VT_Number:
        output->SetNumber(input.GetNumber());
        break;
    case GFxValue::VT_String:
        output->SetString(pGlobalContext->CreateString(input.GetString()));
        break;
    case GFxValue::VT_StringW:
        output->SetString(pGlobalContext->CreateString(input.GetStringW()));
        break;
    }
}

// FUNCTION: 0x0094E8B0
UInt GFxMovieRoot::GetVariableArraySize(const char *name)
{
    if (!pLevel0Movie)
        return 0;

    GASEnvironment *env = pLevel0Movie->GetASEnvironment();
    GASString path = env->CreateString(name);
    GASValue value;
    if (env->GetVariable(path, &value) && value.IsObject())
    {
        GASObject *object = value.ToObject(env);
        if (object && object->GetObjectType() == GASObjectInterface::Object_Array)
            return static_cast<GASArrayObject *>(object)->GetSize();
    }
    return 0;
}

// FUNCTION: 0x0094E9A0
bool GFxMovieRoot::InvokeAlias(const char *pmethodName, const InvokeAliasInfo &alias, GASValue *presult,
                               const char *pargFmt, va_list args)
{
    if (pLevel0Movie)
    {
        GPtr<GASObject> pthisObj = alias.ThisObject;
        GPtr<GFxASCharacter> pthisChar;
        if (alias.ThisChar)
            pthisChar = alias.ThisChar->ResolveCharacter(this);
        GASObjectInterface *pthis = pthisObj ? static_cast<GASObjectInterface *>(pthisObj.GetPtr())
                                             : static_cast<GASObjectInterface *>(pthisChar.GetPtr());
        GASEnvironment *penv = pLevel0Movie->GetASEnvironment();
        GASValue method(alias.Function);
        return GAS_InvokeParsed(method, presult, pthis, penv, pargFmt, args, pmethodName);
    }
    return false;
}

// FUNCTION: 0x0094EA90
void GFxMovieRoot::SetExternalInterfaceRetVal(const GFxValue &value)
{
    GFxValue2ASValue(value, &ExternalIntfRetVal);
}

// FUNCTION: 0x0094EAB0
void GFxMovieRoot::OnMovieFocus(bool set)
{
    if (!set)
        pKeyboardState->ResetState();
    MovieIsFocused = set;
    GPtr<GFxIMEManager> ime = GetIMEManager();
    if (ime)
        ime->SetActiveMovie(this);
}

// Resolves Selection.modalClip to its GFxSprite if still alive.
// From src/ThirdParty_Scaleform/0x0094EB00_FUN_0094EB00.cpp
// FUNCTION: 0x0094EB00
GFxSprite *GFxMovieRoot::GetModalClip()
{
    if (ModalClip)
    {
        GPtr<GFxASCharacter> pchar = ModalClip->ResolveCharacter(this);
        if (pchar)
            return static_cast<GFxSprite *>(pchar.GetPtr());
    }
    return 0;
}

// FUNCTION: 0x0094EB40
void GFxMovieRoot::DisplayTopmostLevelCharacters(GFxDisplayContext &context) const
{
    UPInt count = TopmostLevelCharacters.size();
    for (UPInt i = 0; i < count; ++i)
        TopmostLevelCharacters[i]->Display(context);
}

struct GFxTestStreamState : public GFxState
{
    int TestStatus;
    virtual void GetParameter(const char *name, GFxString *val);
    virtual void SetParameter(const char *name, const char *val);
};

// Reads or records an elapsed timer value.
// From src/ThirdParty_Scaleform/0x0094EB80_FUN_0094EB80.cpp
// FUNCTION: 0x0094EB80
UInt64 GFxMovieRoot::GetASTimerMs() const
{
    UInt64 result;
    char buf[64];
    GFxTestStreamState *pstream =
        static_cast<GFxTestStreamState *>(GetStateAddRef(static_cast<GFxState::StateType>(0x20)));
    if (pstream)
    {
        pstream->Release();
        if (!pstream->TestStatus)
        {
            result = GTimer::GetTicks() / 1000 - unkA98;
            gfc_sprintf(buf, 64, "%lld", result);
            pstream->SetParameter("timer", buf);
        }
        else
        {
            GFxString s;
            pstream->GetParameter("timer", &s);
            result = _strtoui64(s.ToCStr(), 0, 10);
        }
    }
    else
    {
        result = GTimer::GetTicks() / 1000 - unkA98;
    }
    return result;
}

// FUNCTION: 0x0094ECC0
void GFxPlaceObject2::ExecuteStateReverse(GFxSprite *m, int frame)
{
    switch (PlaceType)
    {
    case Place_Add:
        m->RemoveDisplayObject(Pos.Depth, (TagType == GFxTag_PlaceObject) ? Pos.CharacterId : GFxResourceId());
        break;

    case Place_Move: {
        GFxCharPosInfo pos;
        UInt frameVar = frame;
        UInt flags = GFxSprite::FindPrev_AllowMove;
        if (Pos.HasCxform)
            flags |= GFxSprite::FindPrev_NeedCXForm;
        if (Pos.HasMatrix)
            flags |= GFxSprite::FindPrev_NeedMatrix;
        if (Pos.BlendMode)
            flags |= GFxSprite::FindPrev_NeedBlend;
        if (Pos.TextFilter)
            flags |= GFxSprite::FindPrev_NeedFilters;
        if (m->FindPreviousPlaceObjectInfo(&pos, &frameVar, Pos.Depth, GFxResourceId(), flags))
            ExecuteWithPos(pos, m);
    }
    break;

    case Place_Replace: {
        GFxCharPosInfo pos;
        UInt frameVar = frame;
        UInt flags = 0;
        if (Pos.HasCxform)
            flags |= GFxSprite::FindPrev_NeedCXForm;
        if (Pos.HasMatrix)
            flags |= GFxSprite::FindPrev_NeedMatrix;
        if (Pos.BlendMode)
            flags |= GFxSprite::FindPrev_NeedBlend;
        if (Pos.TextFilter)
            flags |= GFxSprite::FindPrev_NeedFilters;
        GFxPlaceObject2 *ptag = m->FindPreviousPlaceObjectInfo(&pos, &frameVar, Pos.Depth, GFxResourceId(), flags);
        if (ptag)
            ptag->ExecuteWithPos(pos, m, frameVar);
    }
    break;
    }
}

// FUNCTION: 0x0094EE90
void GFxRemoveObject2::ExecuteStateReverse(GFxSprite *m, int frame)
{
    GFxCharPosInfo pos;
    UInt frameVar = frame;
    GFxPlaceObject2 *ptag = m->FindPreviousPlaceObjectInfo(&pos, &frameVar, Depth, Id, 0);
    if (ptag)
        ptag->ExecuteWithPos(pos, m, frameVar);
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

// Reads a LoadVars file (UTF-8 or UTF-16 with a byte order mark) into pdata.
// From src/ThirdParty_Scaleform/0x0094EFC0_FUN_0094EFC0.cpp
// FUNCTION: 0x0094EFC0
bool GFx_ReadLoadVariables(GFile *pfile, GFxString *pdata, SInt *pfileLen)
{
    *pfileLen = pfile->GetLength();
    if (!*pfileLen)
        return false;
    GFxString str;
    UInt16 *pbuf = (UInt16 *)GMemory::Alloc(*pfileLen);
    pfile->Read((UByte *)pbuf, *pfileLen);
    SInt length = *pfileLen;
    UInt16 bom = *pbuf;
    if (bom == 0xFEFF)
    {
        UInt16 *p = pbuf + 1;
        SInt n = length / 2 - 1;
        for (SInt i = 0; i < n; ++i)
        {
            p[i] = p[i];
        }
        str.AppendString(reinterpret_cast<const wchar_t *>(p), n);
    }
    else if (bom == 0xFFFE)
    {
        UInt16 *p = pbuf + 1;
        SInt n = length / 2 - 1;
        for (SInt i = 0; i < n; ++i)
            p[i] = (p[i] << 8) | (p[i] >> 8);
        str.AppendString(reinterpret_cast<const wchar_t *>(p), n);
    }
    else
    {
        char *p = (char *)pbuf;
        if (length > 2 && (UByte)p[0] == 0xEF && (UByte)p[1] == 0xBB && (UByte)p[2] == 0xBF)
            str.AppendString(p + 3, length - 3);
        else
            str.AppendString(p, length);
    }
    GASGlobalContext::Unescape(str.ToCStr(), str.GetSize(), pdata);
    GMemory::Free(pbuf);
    return true;
}

// FUNCTION: 0x0094F0F0
GFxInputEventsQueue::GFxInputEventsQueue()
{
    First = 0;
    Count = 0;
    PendingMouseMask = 0;
}

// FUNCTION: 0x0094F110 GFxLogBase<GFxLog>::LogScriptError

// FUNCTION: 0x0094F160 std::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>::node_hashf>

// The two orders FillTabableArray sorts the tab stops in (a static instance of
// each is passed to GAlg::QuickSort).
struct GFxTabIndexSortFunctor
{
    bool operator()(const GFxASCharacter *p1, const GFxASCharacter *p2) const
    {
        return p1->GetTabIndex() < p2->GetTabIndex();
    }
};

// FUNCTION: 0x0094F180 GAlg::SwapElements<GPtr<GFxASCharacter> >
// FUNCTION: 0x00951960 GAlg::QuickSort<std::garray<GPtr<GFxASCharacter> >,GFxTabIndexSortFunctor>
// FUNCTION: 0x00951CA0 GAlg::QuickSort<std::garray<GPtr<GFxASCharacter> >,GFxAutoTabSortFunctor>
static GFxTabIndexSortFunctor TabIndexOrder;

// FUNCTION: 0x0094F1F0 GFxMovieRoot::InvokeAliasInfo::operator=

// The entity under the mouse changed, or it is gone without having been cleared.
// FUNCTION: 0x0094F280
bool GFxMouseState::IsTopmostEntityChanged()
{
    GPtr<GFxASCharacter> curTopmost = TopmostEntity;
    GPtr<GFxASCharacter> prevTopmost = PrevTopmostEntity;
    return !(curTopmost == prevTopmost && (curTopmost || TopmostEntityIsNull) &&
             (prevTopmost || PrevTopmostEntityIsNull));
}

// FUNCTION: 0x00951840 std::garray<GPtr<GFxASCharacter> >::resize_impl
// FUNCTION: 0x0094F360 GFxLoadQueueEntry::PConstruct
// FUNCTION: 0x0094F3D0 GFxLoadQueueEntry::GFxLoadQueueEntry
// FUNCTION: 0x0094F470
GFxLoadQueueEntry::GFxLoadQueueEntry(SInt levelArg, const GFxString &urlArg, LoadMethod methodArg, bool loadingVarsArg,
                                     bool queitOpenArg)
{
    LoadTypeFlags typeFlagVar;
    if (loadingVarsArg)
    {
        typeFlagVar = LTF_VarsFlag;
    }
    else
    {
        typeFlagVar = urlArg ? LTF_None : LTF_UnloadFlag;
    }
    PConstruct((LoadType)(typeFlagVar | LTF_LevelFlag), NULL, levelArg, urlArg, methodArg, queitOpenArg);
}

// FUNCTION: 0x0094F510
GFxMoviePreloadTask::GFxMoviePreloadTask(GFxMovieRoot *pmovieRoot, const GFxString &url, bool stripped, bool quietOpen)
    : GFxTask(GFxTask::Id_MovieDataLoad), Url(url), Done(0)
{
    pLoadStates = *new GFxLoadStates(pmovieRoot->pLevel0Def->pLoaderImpl, pmovieRoot->GetSharedImpl());
    LoadFlags =
        (pmovieRoot->pLevel0Def->GetLoadFlags() & ~(GFxLoader::LoadWaitCompletion | GFxLoader::LoadWaitFrame1)) |
        GFxLoader::LoadImageFiles;
    if (quietOpen)
        LoadFlags |= GFxLoader::LoadQuietOpen;
    pmovieRoot->GetLevel0Path(&Level0Path);
    if (stripped)
        UrlStrGfx = GFx_MakeGfxUrl(Url);
}

// FUNCTION: 0x0094F640 GFxMoviePreloadTask::~GFxMoviePreloadTask
// FUNCTION: 0x0094F6C0 GFxMoviePreloadTask::`scalar deleting destructor'

// FUNCTION: 0x0094F6E0
bool GFxMoviePreloadTask::IsDone() const
{
    UInt32 done = Done;
    _ReadWriteBarrier();
    return done == 1;
}

// FUNCTION: 0x0094F6F0
GFxLoadQueueEntry::~GFxLoadQueueEntry()
{
}

// FUNCTION: 0x0094F790
bool GFxLoadQueueEntryMT_LoadMovie::IsPreloadingFinished()
{
    return pPreloadTask->IsDone();
}

// FUNCTION: 0x0094F7C0
bool GFxLoadVarsTask::GetData(GFxString *data, SInt *fileLen, bool *succeeded) const
{
    // One read of the flag Execute sets from the loading thread.
    UInt32 done = Done;
    if (done != 1)
        return false;
    *data = Data;
    *fileLen = FileLen;
    *succeeded = Succeeded;
    return true;
}

#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x0094F800
GFxLoadXMLTask::GFxLoadXMLTask(GFxLoadStates *pls, const GFxString &level0Path, const GFxString &url,
                               GFxLoadQueueEntry::LoadHolder xmlHolder)
    : GFxTask(Id_MovieDataLoad), pLoadStates(pls), Level0Path(level0Path), Url(url), pXMLLoader(xmlHolder.Loader),
      Done(0)
{
}

// FUNCTION: 0x0094F8B0
bool GFxLoadQueueEntryMT_LoadXML::LoadFinished()
{
    if (!pQueueEntry->Canceled)
    {
        if (!static_cast<GFxLoadXMLTask *>(pTask.GetPtr())->IsDone())
            return false;
        GASEnvironment *penv = pMovieRoot->pLevel0Movie->GetASEnvironment();
        static_cast<GFxXMLFileLoader *>(pQueueEntry->XMLHolder.Loader.GetPtr())
            ->InitASXml(penv, pQueueEntry->XMLHolder.ASObj.ToObject(penv));
    }
    return true;
}

#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x0094F900
GFxLoadCSSTask::GFxLoadCSSTask(GFxLoadStates *pls, const GFxString &level0Path, const GFxString &url,
                               GFxLoadQueueEntry::LoadHolder cssHolder)
    : GFxTask(Id_MovieDataLoad), pLoadStates(pls), Level0Path(level0Path), Url(url), pCSSLoader(cssHolder.Loader),
      Done(0)
{
}

// FUNCTION: 0x0094F9B0 GFxLoadXMLTask::~GFxLoadXMLTask
// FUNCTION: 0x0094FA20 GFxLoadXMLTask::`scalar deleting destructor'

// FUNCTION: 0x0094FA40
bool GFxLoadXMLTask::IsDone() const
{
    UInt32 done = Done;
    _ReadWriteBarrier();
    return done == 1;
}

// FUNCTION: 0x0094FA50
bool GFxLoadQueueEntryMT_LoadCSS::LoadFinished()
{
    if (!pQueueEntry->Canceled)
    {
        if (!static_cast<GFxLoadCSSTask *>(pTask.GetPtr())->IsDone())
            return false;
        GASEnvironment *penv = pMovieRoot->pLevel0Movie->GetASEnvironment();
        static_cast<GFxASCSSFileLoader *>(pQueueEntry->CSSHolder.Loader.GetPtr())
            ->Init(penv, pQueueEntry->CSSHolder.ASObj.ToObject(penv));
    }
    return true;
}

// FUNCTION: 0x0094FAA0
void GFxMovieRoot::DragState::InitCenterDelta(bool lockCenter)
{
    LockCenter = lockCenter;
    if (!lockCenter)
    {
        Matrix parentMatrix;
        GFxASCharacter *pch = pCharacter;
        GFxASCharacter *pparent = pch->GetParent();
        if (pparent)
            parentMatrix = pparent->GetWorldMatrix();
        GPointF mouse = pch->GetMovieRoot()->GetMouseState(0)->GetLastPosition();
        GPointF local;
        parentMatrix.TransformByInverse(&local, mouse);
        Matrix own = pch->GetMatrix();
        CenterDelta.x = own.M_[0][2] - local.x;
        CenterDelta.y = own.M_[1][2] - local.y;
    }
}

// Updates viewport bounds, scale and transform.
// From src/ThirdParty_Scaleform/0x0094FB80_FUN_0094FB80.cpp
// FUNCTION: 0x0094FB80
void GFxMovieRoot::UpdateViewport()
{
    GRectF old = VisibleFrameRect;
    float oldtx = ViewOffsetX, oldty = ViewOffsetY, oldsx = ViewScaleX, oldsy = ViewScaleY, oldinv = PixelScale;
    if (pLevel0Def)
    {
        GRectF viewport;
        int ix = Viewport.Left;
        viewport.Left = PixelsToTwips<float>((float)ix);
        int iy = Viewport.Top;
        viewport.Top = PixelsToTwips<float>((float)iy);
        viewport.Right = PixelsToTwips<float>((float)(Viewport.Width + ix));
        viewport.Bottom = PixelsToTwips<float>((float)(Viewport.Height + iy));
        float width = viewport.Width(), height = viewport.Height();
        GFxMovieDataDef::LoadTaskData *rect = pLevel0Def->GetDataDef()->pData;
        GRectF movie;
        movie.Left = rect->Header.FrameRect.Left;
        movie.Right = rect->Header.FrameRect.Right;
        float rw = movie.Width();
        movie.Top = rect->Header.FrameRect.Top;
        movie.Bottom = rect->Header.FrameRect.Bottom;
        float rh = movie.Height();
        switch (ViewScaleMode)
        {
        case SM_NoScale: {
            float scaledw = Viewport.AspectRatio * width * Viewport.Scale;
            float scaledh = height * Viewport.Scale;
            switch (ViewAlignment)
            {
            case Align_Center:
                VisibleFrameRect.Left = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rw * 0.5 - scaledw * 0.5));
                VisibleFrameRect.Top = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rh * 0.5 - scaledh * 0.5));
                break;
            case Align_TopLeft:
                VisibleFrameRect.Left = 0.0f;
                VisibleFrameRect.Top = 0.0f;
                break;
            case Align_TopCenter:
                VisibleFrameRect.Left = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rw * 0.5 - scaledw * 0.5));
                VisibleFrameRect.Top = 0.0f;
                break;
            case Align_TopRight:
                VisibleFrameRect.Left = rw - scaledw;
                VisibleFrameRect.Top = 0.0f;
                break;
            case Align_BottomLeft:
                VisibleFrameRect.Left = 0.0f;
                VisibleFrameRect.Top = rh - scaledh;
                break;
            case Align_BottomCenter:
                VisibleFrameRect.Left = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rw * 0.5 - scaledw * 0.5));
                VisibleFrameRect.Top = rh - scaledh;
                break;
            case Align_BottomRight:
                VisibleFrameRect.Left = rw - scaledw;
                VisibleFrameRect.Top = rh - scaledh;
                break;
            case Align_CenterLeft:
                VisibleFrameRect.Left = 0.0f;
                VisibleFrameRect.Top = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rh * 0.5 - scaledh * 0.5));
                break;
            case Align_CenterRight:
                VisibleFrameRect.Left = rw - scaledw;
                VisibleFrameRect.Top = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rh * 0.5 - scaledh * 0.5));
                break;
            }
            VisibleFrameRect.Right = scaledw + VisibleFrameRect.Left;
            VisibleFrameRect.Bottom = VisibleFrameRect.Top + scaledh;
            ViewOffsetX = TwipsToPixels<float>(VisibleFrameRect.Left);
            ViewOffsetY = TwipsToPixels<float>(VisibleFrameRect.Top);
            ViewScaleX = Viewport.AspectRatio * Viewport.Scale;
            ViewScaleY = Viewport.Scale;
            break;
        }
        case SM_ShowAll:
        case SM_NoBorder: {
            float aw = Viewport.AspectRatio * width;
            if ((ViewScaleMode == SM_ShowAll && aw / rw < height / rh) ||
                (ViewScaleMode == SM_NoBorder && aw / rw > height / rh))
            {
                float nh = rw * height / aw;
                VisibleFrameRect.Left = 0.0f;
                VisibleFrameRect.Top = rh * 0.5 - nh * 0.5;
                VisibleFrameRect.Right = (volatile float &)VisibleFrameRect.Left + rw;
                VisibleFrameRect.Bottom = nh + (volatile float &)VisibleFrameRect.Top;
                ViewOffsetX = 0.0f;
                ViewOffsetY = TwipsToPixels<float>((volatile float &)VisibleFrameRect.Top);
                ViewScaleX = width != 0.0f ? rw / width : 0.0f;
                ViewScaleY = ViewScaleX / Viewport.AspectRatio;
            }
            else
            {
                float nw = aw * rh / height;
                VisibleFrameRect.Left = rw * 0.5 - nw * 0.5;
                VisibleFrameRect.Top = 0.0f;
                VisibleFrameRect.Right = (volatile float &)VisibleFrameRect.Left + nw;
                VisibleFrameRect.Bottom = rh + (volatile float &)VisibleFrameRect.Top;
                ViewOffsetX = TwipsToPixels<float>((volatile float &)VisibleFrameRect.Left);
                ViewOffsetY = 0.0f;
                ViewScaleY = height != 0.0f ? rh / height : 0.0f;
                ViewScaleX = ViewScaleY * Viewport.AspectRatio;
            }
            break;
        }
        case SM_ExactFit:
            VisibleFrameRect.Top = 0.0f;
            VisibleFrameRect.Left = 0.0f;
            VisibleFrameRect.Right = (volatile float &)VisibleFrameRect.Left + rw;
            VisibleFrameRect.Bottom = (volatile float &)VisibleFrameRect.Top + rh;
            ViewOffsetY = 0.0f;
            ViewOffsetX = 0.0f;
            ViewScaleX =
                width != 0.0f
                    ? (float)((volatile float &)VisibleFrameRect.Right - (volatile float &)VisibleFrameRect.Left) /
                          width
                    : 0.0f;
            ViewScaleY =
                height != 0.0f
                    ? (float)((volatile float &)VisibleFrameRect.Bottom - (volatile float &)VisibleFrameRect.Top) /
                          height
                    : 0.0f;
            break;
        }
        float isx = 1.0f / ViewScaleX, isy = 1.0f / ViewScaleY;
        PixelScale = isy < isx ? isx : isy;
    }
    else
    {
        ViewOffsetX = ViewOffsetY = 0.0f;
        ViewScaleX = ViewScaleY = 1.0f;
        PixelScale = TwipsToPixels<float>(20.0f);
    }
    ViewportMatrix = GMatrix2D::Translation(-VisibleFrameRect.Left, -VisibleFrameRect.Top);
    float xs = Viewport.Width / VisibleFrameRect.Width();
    float ys = Viewport.Height / VisibleFrameRect.Height();
    ViewportMatrix.M_[0][0] *= xs;
    ViewportMatrix.M_[0][1] *= xs;
    ViewportMatrix.M_[0][2] *= xs;
    ViewportMatrix.M_[1][0] *= ys;
    for (int col = 1; col < 3; ++col)
        ViewportMatrix.M_[1][col] *= ys;
    ViewportMatrix.AppendTranslation((float)Viewport.Left, (float)Viewport.Top);
    if (old.Left != VisibleFrameRect.Left || old.Right != VisibleFrameRect.Right || old.Top != VisibleFrameRect.Top ||
        old.Bottom != VisibleFrameRect.Bottom || oldtx != ViewOffsetX || oldty != ViewOffsetY || oldsx != ViewScaleX ||
        oldsy != ViewScaleY || oldinv != PixelScale)
        DirtyFlag = true;
}

// FUNCTION: 0x009503F0
UInt GFxMovieRoot::HandleEvent(const GFxEvent &event)
{
    if (!IsMovieFocused() && event.Type != GFxEvent::SetFocus)
        return 0;

    if (pKeyboardState && event.SpecialKeysState.States)
    {
        pKeyboardState->SetKeyToggled(0x90, event.SpecialKeysState.IsNumToggled());
        pKeyboardState->SetKeyToggled(0x14, event.SpecialKeysState.IsCapsToggled());
        pKeyboardState->SetKeyToggled(0x91, event.SpecialKeysState.IsScrollToggled());
    }

    int type = event.Type;
    if (type == GFxEvent::SetFocus)
    {
        OnMovieFocus(true);
        return 1;
    }

    const GFxMouseEvent &mouse = static_cast<const GFxMouseEvent &>(event);
    GPointF pos;
    pos.x = PixelsToTwips(ViewScaleX * mouse.x + ViewOffsetX);
    pos.y = PixelsToTwips(ViewScaleY * mouse.y + ViewOffsetY);

    switch (type)
    {
    case GFxEvent::MouseMove: {
        const GFxMouseEvent &me = static_cast<const GFxMouseEvent &>(event);
        if (me.MouseIndex < MouseCursorCount)
        {
            unkF8.PushMouseMove(me.MouseIndex, pos);
            return 3;
        }
        break;
    }
    case GFxEvent::MouseUp: {
        const GFxMouseEvent &me = static_cast<const GFxMouseEvent &>(event);
        if (me.MouseIndex < MouseCursorCount)
        {
            unkF8.PushMouseButtons(me.MouseIndex, pos, UInt16(1 << me.Button), 0x80);
            return 3;
        }
        break;
    }
    case GFxEvent::MouseDown: {
        const GFxMouseEvent &me = static_cast<const GFxMouseEvent &>(event);
        if (me.MouseIndex < MouseCursorCount)
        {
            unkF8.PushMouseButtons(me.MouseIndex, pos, UInt16(1 << me.Button), 0);
            return 3;
        }
        break;
    }
    case GFxEvent::MouseWheel: {
        const GFxMouseEvent &me = static_cast<const GFxMouseEvent &>(event);
        if (me.MouseIndex < MouseCursorCount)
        {
            unkF8.PushMouseWheel(me.MouseIndex, pos, SInt(me.ScrollDelta));
            return 3;
        }
        break;
    }
    case GFxEvent::KeyDown: {
        const GFxKeyEvent &ke = static_cast<const GFxKeyEvent &>(event);
        if (pKeyboardState)
            pKeyboardState->SetKeyDown(ke.KeyCode, ke.AsciiCode, ke.SpecialKeysState);
        unkF8.PushKeyDown(UInt16(ke.KeyCode), ke.AsciiCode, ke.SpecialKeysState);
        if (ke.WcharCode >= 32 && ke.WcharCode != 127)
            unkF8.PushCharacter(ke.WcharCode);
        return 3;
    }
    case GFxEvent::KeyUp: {
        const GFxKeyEvent &ke = static_cast<const GFxKeyEvent &>(event);
        if (pKeyboardState)
            pKeyboardState->SetKeyUp(ke.KeyCode, ke.AsciiCode, ke.SpecialKeysState);
        unkF8.PushKeyUp(UInt16(ke.KeyCode), ke.AsciiCode, ke.SpecialKeysState);
        return 3;
    }
    case GFxEvent::CharEvent:
        unkF8.PushCharacter(static_cast<const GFxCharEvent &>(event).WcharCode);
        return 3;
    case GFxEvent::IMEEvent: {
        const GFxIMEEvent &ime = static_cast<const GFxIMEEvent &>(event);
        GFxIMEManager *pime = (GFxIMEManager *)GetStateAddRef(GFxState::State_IMEManager);
        if (pime)
        {
            UInt handled = pime->HandleIMEEvent(this, ime);
            pime->Release();
            return handled;
        }
        return HandleKoreanIME(ime);
    }
    case GFxEvent::KillFocus:
        OnMovieFocus(false);
        break;
    }
    return 0;
}

// FUNCTION: 0x009506F0
void GFxMovieRoot::NotifyMouseState(Float x, Float y, UInt buttons, UInt index)
{
    GPointF pos;
    pos.x = PixelsToTwips(ViewScaleX * x + ViewOffsetX);
    pos.y = PixelsToTwips(ViewScaleY * y + ViewOffsetY);
    if (index < MouseCursorCount)
    {
        unkF8.PushMouseMove(index, pos);
        UInt old = MouseState[index].GetButtonsState();
        UInt bit = 1;
        int count = 16;
        do
        {
            UInt current = bit & buttons;
            if (!current || (old & bit))
            {
                UInt previous = bit & old;
                if (previous && !current)
                    unkF8.PushMouseButtons(index, pos, UInt16(previous), 0x80);
            }
            else
                unkF8.PushMouseButtons(index, pos, UInt16(current), 0);
            bit *= 2;
        } while (--count);
    }
}

// FUNCTION: 0x009507D0
void GFxMovieRoot::GetMouseState(UInt index, Float *x, Float *y, UInt *buttons)
{
    if (index < MouseCursorCount)
    {
        GPointF point = MouseState[index].GetLastPosition();
        point.x = (TwipsToPixels(point.x) - ViewOffsetX) / ViewScaleX;
        point.y = (TwipsToPixels(point.y) - ViewOffsetY) / ViewScaleY;
        if (x)
            *x = point.x;
        if (y)
            *y = point.y;
        if (buttons)
            *buttons = MouseState[index].GetButtonsState();
    }
}

// FUNCTION: 0x00950870
bool GFxMovieRoot::HitTest(Float x, Float y, HitTestType type)
{
    GPointF point;
    point.x = ViewScaleX * x + ViewOffsetX;
    point.y = ViewScaleY * y + ViewOffsetY;
    UPInt level = MovieLevels.size();
    if (level > 0)
    {
        point.x = PixelsToTwips(point.x);
        point.y = PixelsToTwips(point.y);
        do
        {
            GFxCharacter *character = MovieLevels[level - 1].pSprite;
            Matrix transform;
            GRectF bounds = character->GetBounds(transform);
            GPointF local;
            GPointF position(point.x, point.y);
            transform.SetIdentity();
            character->GetWorldMatrix(&transform);
            transform.TransformByInverse(&local, position);
            if (local.x <= bounds.Right && local.x >= bounds.Left && local.y <= bounds.Bottom && local.y >= bounds.Top)
            {
                switch (type)
                {
                case HitTest_Bounds:
                    if (character->PointTestLocal(local, 0))
                        return true;
                    break;
                case HitTest_Shapes:
                    if (character->PointTestLocal(local, GFxCharacter::HitTest_TestShape))
                        return true;
                    break;
                case HitTest_ButtonEvents:
                    if (character->GetTopMostMouseEntity(local, false, 0))
                        return true;
                    break;
                case HitTest_ShapesNoInvisible:
                    if (character->PointTestLocal(local, GFxCharacter::HitTest_TestShape |
                                                             GFxCharacter::HitTest_IgnoreInvisible))
                        return true;
                    break;
                }
            }
        } while (--level);
    }
    return false;
}

// FUNCTION: 0x009509E0
bool GFxMovieRoot::GotoLabeledFrame(const char *label, SInt offset)
{
    if (!pLevel0Movie)
        return false;
    UInt frame = UInt(-1);
    if (pLevel0Def->GetDataDef()->GetLabeledFrame(label, &frame, false))
    {
        GotoFrame(frame + offset);
        return true;
    }
    if (GetLog())
        GetLog()->LogScriptError("Error: MovieImpl::GotoLabeledFrame('%s') unknown label\n", label);
    return false;
}

// FUNCTION: 0x00950A90
bool GFxMovieRoot::InvokeAlias(const char *pmethodName, const InvokeAliasInfo &alias, GASValue *presult, UInt numArgs)
{
    if (pLevel0Movie)
    {
        GPtr<GASObject> pthisObj = alias.ThisObject;
        GPtr<GFxASCharacter> pthisChar;
        if (alias.ThisChar)
            pthisChar = alias.ThisChar->ResolveCharacter(this);
        GASObjectInterface *pthis = pthisObj ? static_cast<GASObjectInterface *>(pthisObj.GetPtr())
                                             : static_cast<GASObjectInterface *>(pthisChar.GetPtr());
        GASEnvironment *penv = pLevel0Movie->GetASEnvironment();
        GASValue method(alias.Function);
        return GAS_Invoke(method, presult, pthis, penv, numArgs, penv->GetTopIndex(), pmethodName);
    }
    return false;
}

struct GFxAutoTabSortFunctor
{
    bool operator()(const GFxASCharacter *p1, const GFxASCharacter *p2) const;
};

// Rows that are within 20 twips of each other are ordered left to right, others top to bottom.
// FUNCTION: 0x00950B90
bool GFxAutoTabSortFunctor::operator()(const GFxASCharacter *p1, const GFxASCharacter *p2) const
{
    GRenderer::Matrix m1 = p1->GetLevelMatrix();
    GRenderer::Matrix m2 = p2->GetLevelMatrix();
    GRectF r1 = m1.EncloseTransform(p1->GetFocusRect());
    GRectF r2 = m2.EncloseTransform(p2->GetFocusRect());
    GPointF c1((r1.Left + r1.Right) * 0.5f, (r1.Top + r1.Bottom) * 0.5f);
    GPointF c2((r2.Left + r2.Right) * 0.5f, (r2.Top + r2.Bottom) * 0.5f);
    bool sameRow = GTL::gabs(r1.Top - r2.Top) <= 20.0f || GTL::gabs(r1.Bottom - r2.Bottom) <= 20.0f ||
                   GTL::gabs(c1.y - c2.y) <= 20.0f;
    if (!sameRow)
        return c1.y < c2.y;
    return c1.x < c2.x;
}

// FUNCTION: 0x00950D30
void GFxMovieRoot::SetModalClip(GFxSprite *pmovie)
{
    if (!pmovie)
        ModalClip = 0;
    else
        ModalClip = pmovie->GetCharacterHandle();
}

// FUNCTION: 0x00950DB0
void GFxMovieRoot::DisplayFocusRect(const GFxDisplayContext &context)
{
    GPtr<GFxASCharacter> focused = LastFocused;
    if (focused && IsShowingRect && focused->IsFocusRectEnabled())
    {
        GRenderer::Matrix worldMat = focused->GetWorldMatrix();
        GRectF localRect = focused->GetFocusRect();

        if (localRect.IsNull())
            return;

        if (!VisibleFrameRect.Intersects(worldMat.EncloseTransform(localRect)))
            if (!(context.GetRenderFlags() & GFxRenderConfig::RF_NoViewCull))
                return;

        GRenderer *renderer = context.GetRenderer();
        GRectF worldRect = worldMat.EncloseTransform(localRect);

        renderer->SetCxform(GRenderer::Cxform());
        renderer->SetMatrix(GRenderer::Matrix());

        static const UInt16 triIndices[24] = {0, 1, 2, 2, 1, 3, 2, 4, 5,  5,  4, 6,
                                              7, 3, 8, 8, 3, 9, 5, 9, 10, 10, 9, 11};

#define CLAMP_COORD(c) (((c) > 32767) ? 32767.0f : (((c) < -32768) ? -32768.0f : (c)))
#define CLAMP_PT(p) GPointF(CLAMP_COORD((p).x), CLAMP_COORD((p).y))

        GPointF corners[4];
        corners[0] = CLAMP_PT(worldRect.TopLeft());
        corners[1] = CLAMP_PT(worldRect.TopRight());
        corners[2] = CLAMP_PT(worldRect.BottomRight());
        corners[3] = CLAMP_PT(worldRect.BottomLeft());

#undef CLAMP_PT
#undef CLAMP_COORD

        GRenderer::VertexXY16i verts[12];
        verts[0].x = (SInt16)corners[0].x;
        verts[0].y = (SInt16)corners[0].y;
        verts[1].x = (SInt16)corners[1].x;
        verts[1].y = (SInt16)corners[1].y;
        verts[2].x = (SInt16)corners[0].x;
        verts[2].y = (SInt16)corners[0].y + 40;
        verts[3].x = (SInt16)corners[1].x;
        verts[3].y = (SInt16)corners[1].y + 40;
        verts[4].x = (SInt16)corners[0].x + 40;
        verts[4].y = (SInt16)corners[0].y + 40;
        verts[5].x = (SInt16)corners[3].x;
        verts[5].y = (SInt16)corners[3].y - 40;
        verts[6].x = (SInt16)corners[3].x + 40;
        verts[6].y = (SInt16)corners[3].y - 40;
        verts[7].x = (SInt16)corners[1].x - 40;
        verts[7].y = (SInt16)corners[1].y + 40;
        verts[8].x = (SInt16)corners[2].x - 40;
        verts[8].y = (SInt16)corners[2].y - 40;
        verts[9].x = (SInt16)corners[2].x;
        verts[9].y = (SInt16)corners[2].y - 40;
        verts[10].x = (SInt16)corners[3].x;
        verts[10].y = (SInt16)corners[3].y;
        verts[11].x = (SInt16)corners[2].x;
        verts[11].y = (SInt16)corners[2].y;

        renderer->SetVertexData(verts, 12, GRenderer::Vertex_XY16i);
        renderer->FillStyleColor(GColor(255, 255, 0, 255));
        renderer->SetIndexData(triIndices, 24, GRenderer::Index_16);
        renderer->DrawIndexedTriList(0, 0, 24, 0, 8);
        renderer->SetVertexData(0, 0, GRenderer::Vertex_None);
        renderer->SetIndexData(0, 0, GRenderer::Index_None);
    }
}

// FUNCTION: 0x00951270
void GFxMovieRoot::HideFocusRect()
{
    if (IsShowingRect)
    {
        GPtr<GFxASCharacter> focused = LastFocused;
        // the focused character may refuse to lose the focus
        if (focused && focused->GetParent() && !focused->OnLosingKeyboardFocus(0, GFx_FocusMovedByKeyboard))
            return;
    }
    IsShowingRect = false;
}

// FUNCTION: 0x00951320
void GFxMovieRoot::QueueSetFocusTo(GFxASCharacter *ch, GFxASCharacter *ptopMostCh, GFxFocusMovedType fmt)
{
    GPtr<GFxASCharacter> previous = LastFocused;
    if (previous == ch)
        return;
    GPtr<GFxIMEManager> ime = GetIMEManager();
    if (ime)
    {
        // the IME may keep the focus where it is
        ch = ime->HandleFocus(this, previous, ch, ptopMostCh);
        if (previous == ch)
            return;
    }
    if (previous && previous->GetParent() && !previous->OnLosingKeyboardFocus(ch, fmt))
        return;
    if (ch)
        ch->OnGettingKeyboardFocus();
    GASSelection::QueueSetFocus(GetLevelMovie(0)->GetASEnvironment(), ch, fmt);
}

// FUNCTION: 0x00951460
void GFxMovieRoot::TransferFocus(GFxASCharacter *pNewFocus, GFxFocusMovedType fmt)
{
    GPtr<GFxASCharacter> previous = LastFocused;
    if (previous != pNewFocus)
    {
        if (previous && previous->GetParent())
            previous->OnFocus(GFxASCharacter::KillFocus, pNewFocus, fmt);
        LastFocused = pNewFocus;
        if (pNewFocus)
            pNewFocus->OnFocus(GFxASCharacter::SetFocus, previous, fmt);
        GASSelection::BroadcastOnSetFocus(GetLevelMovie(0)->GetASEnvironment(), previous, pNewFocus);
    }
}

// FUNCTION: 0x00951580 GFxCharPosInfo::operator=

// FUNCTION: 0x00951620
void GFxSetBackgroundColor::Read(GFxLoadProcess *p)
{
    p->GetStream()->ReadRgb(&Color);
    p->LogParse("  SetBackgroundColor: (%d %d %d)\n", Color.GetRed(), Color.GetGreen(), Color.GetBlue());
}

// FUNCTION: 0x00951670
GFxMouseState::GFxMouseState()
{
    LastPosition.y = 0.0f;
    LastPosition.x = 0.0f;
    TopmostEntityIsNull = 0;
    PrevTopmostEntityIsNull = 0;
    MouseInsideEntityLast = 0;
    unk2C_3 = 0;
    unk2C_4 = 0;
    CursorType = 0;
    PrevButtonsState = 0;
    CurButtonsState = 0;
}

GPtr<GFxASCharacter> (GFxMouseState::*EmitGFxMouseState_GetActiveEntity())();

// From src/ThirdParty_Scaleform/0x009516A0_FUN_009516A0.cpp
// FUNCTION: 0x009516A0
void GFxMouseState::UpdateState(const GFxInputEventsQueue::Entry *event)
{
    unk2C_4 = 1;
    UInt old = CurButtonsState;
    unsigned char &flagsByte = *reinterpret_cast<unsigned char *>(&CursorType + 1);
    unsigned char flags = *static_cast<volatile unsigned char *>(&flagsByte);
    PrevButtonsState = old;
    UInt16 mask = event->Mouse.Buttons;
    if (mask)
    {
        if (!(event->Mouse.Flags & GFxInputEventsQueue::Entry::MouseMove) &&
            (event->Mouse.Flags & GFxInputEventsQueue::Entry::MouseButtonUp) &&
            (_ReadWriteBarrier(), event->Mouse.Buttons))
            CurButtonsState = old & ~UInt(mask);
        else
            CurButtonsState = old | mask;
    }
    if ((int)event->Mouse.X == (int)LastPosition.x && (int)event->Mouse.Y == (int)LastPosition.y)
        flags &= ~8;
    else
        flags |= 8;
    flagsByte = flags;
    LastPosition = GPointF(event->Mouse.X, event->Mouse.Y);
}

// FUNCTION: 0x00951750 std::garray<GFxMovieRoot::LevelInfo>::resize_impl
template void GTL::garray<GFxMovieRoot::LevelInfo>::resize_impl(size_t);

// FUNCTION: 0x00951820 std::ghashset_entry<GFxMovieRoot::StickyVarNode>::clear
template void GTL::ghashset_entry<
    GTL::ghash_node<GASString, GFxMovieRoot::StickyVarNode *, GASStringHashFunctor>,
    GTL::ghash_node<GASString, GFxMovieRoot::StickyVarNode *, GASStringHashFunctor>::node_hashf>::clear();

// FUNCTION: 0x00951910 std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::~ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>

// From src/ThirdParty_Scaleform/0x00952020_FUN_00952020.cpp
// FUNCTION: 0x00952020 std::ghash_set<std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>::node_hashf> >::find_index_core<std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>::node_ref>
template ptrdiff_t GASStringHash<GFxMovieRoot::StickyVarNode *>::container::find_index_core<
    GTL::ghash_node<GASString, GFxMovieRoot::StickyVarNode *, GASStringHashFunctor>::node_ref>(
    const GTL::ghash_node<GASString, GFxMovieRoot::StickyVarNode *, GASStringHashFunctor>::node_ref &, size_t) const;

// FUNCTION: 0x00952090 std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>

// FUNCTION: 0x009520E0 std::ghash_set::find_index_core
template SPInt GASStringHash<GFxMovieRoot::InvokeAliasInfo>::container::find_index_core<GASString>(const GASString &,
                                                                                                   size_t) const;

// FUNCTION: 0x00952150
void GFxMouseState::SetActiveEntity(GFxASCharacter *pent)
{
    PrevTopmostEntity = TopmostEntity;
    PrevTopmostEntityIsNull = TopmostEntityIsNull;
    TopmostEntity = pent;
    TopmostEntityIsNull = (pent == 0);
}

// FUNCTION: 0x009521F0
void GFxMoviePreloadTask::Execute()
{
    if (UrlStrGfx.GetLength() > 0)
    {
        GFxURLBuilder::LocationInfo location(GFxURLBuilder::File_LoadMovie, UrlStrGfx, Level0Path);
        pDefImpl = *GFxLoaderImpl::CreateMovie_LoadState(pLoadStates, location, LoadFlags, 0);
    }
    if (!pDefImpl)
    {
        GFxURLBuilder::LocationInfo location(GFxURLBuilder::File_LoadMovie, Url, Level0Path);
        pDefImpl = *GFxLoaderImpl::CreateMovie_LoadState(pLoadStates, location, LoadFlags, 0);
    }
    GAtomicOps<UInt32>::Exchange_Sync(&Done, 1);
}

// Shared ICF stub (0x004ECF70).
GFxMovieDefImpl *GFxMoviePreloadTask::GetMoiveDefImpl()
{
    return pDefImpl;
}

// FUNCTION: 0x00952330
void GFxLoadVarsTask::Execute()
{
    GFxURLBuilder::LocationInfo loc(GFxURLBuilder::File_LoadVars, Url, Level0Path);
    GFxString fileName;
    pLoadStates->BuildURL(&fileName, loc);
    GPtr<GFile> pfile = *pLoadStates->OpenFile(fileName.ToCStr(), 0);
    if (pfile)
        Succeeded = GFx_ReadLoadVariables(pfile, &Data, &FileLen);
    else
        Succeeded = true;
    InterlockedExchange((volatile LONG *)&Done, 1);
}

// FUNCTION: 0x00952420
void GFxLoadXMLTask::Execute()
{
    GFxURLBuilder::LocationInfo loc(GFxURLBuilder::File_LoadXML, Url, Level0Path);
    GFxString fileName;
    pLoadStates->BuildURL(&fileName, loc);
    static_cast<GFxXMLFileLoader *>(pXMLLoader.GetPtr())->Load(fileName.ToCStr(), pLoadStates->GetFileOpener());
    InterlockedExchange((volatile LONG *)&Done, 1);
}

// FUNCTION: 0x009524F0
void GFxLoadCSSTask::Execute()
{
    GFxURLBuilder::LocationInfo loc(GFxURLBuilder::File_LoadCSS, Url, Level0Path);
    GFxString fileName;
    pLoadStates->BuildURL(&fileName, loc);
    static_cast<GFxASCSSFileLoader *>(pCSSLoader.GetPtr())->Load(fileName.ToCStr(), pLoadStates->GetFileOpener());
    InterlockedExchange((volatile LONG *)&Done, 1);
}

// Identical to GFxLoadXMLTask::IsDone; the linker folds the two into 0x0094FA40, annotated there.
bool GFxLoadCSSTask::IsDone() const
{
    UInt32 done = Done;
    _ReadWriteBarrier();
    return done == 1;
}

// Nothing is drawn unless some level is visible; the log is cached for the
// duration of the frame.
// FUNCTION: 0x009525C0
void GFxMovieRoot::Display()
{
    if (!pLevel0Movie)
        return;
    bool visible = false;
    UInt i;
    for (i = 0; i < MovieLevels.size(); ++i)
    {
        if (MovieLevels[i].pSprite->GetVisible())
        {
            visible = true;
            break;
        }
    }
    if (!visible)
        return;

    GFxDisplayContext context(pSharedState, pLevel0Def->GetWeakLib(), &pLevel0Def->GetResourceBinding(),
                              GetPixelScale(), ViewportMatrix);
    if (!context.GetRenderConfig() || !context.GetRenderer())
        return;
    CachedLogFlag = true;
    pCachedLog = context.pLog;
    context.GetRenderer()->BeginDisplay(BackgroundColor, Viewport, VisibleFrameRect.Left, VisibleFrameRect.Right,
                                        VisibleFrameRect.Top, VisibleFrameRect.Bottom);
    for (i = 0; i < MovieLevels.size(); ++i)
        MovieLevels[i].pSprite->Display(context);
    DisplayTopmostLevelCharacters(context);
    DisplayFocusRect(context);
    context.GetRenderer()->EndDisplay();
    CachedLogFlag = false;
}

static GFxAutoTabSortFunctor AutoTabOrder;

// FUNCTION: 0x00952740
void GFxMovieRoot::FillTabableArray()
{
    if (unkAB5)
        return;
    bool tabIndexed = false;
    GFxSprite *pmodal;
    if (ModalClip && (pmodal = GetModalClip()) != 0)
        pmodal->FillTabableArray(unkAB8, &tabIndexed);
    else
    {
        for (int i = (int)MovieLevels.size(); i > 0; --i)
            MovieLevels[i - 1].pSprite->FillTabableArray(unkAB8, &tabIndexed);
    }
    if (tabIndexed)
        GAlg::QuickSort(unkAB8, TabIndexOrder);
    else
        GAlg::QuickSort(unkAB8, AutoTabOrder);
    unkAB5 = true;
}

// FUNCTION: 0x00952810
void GFxMovieRoot::InitFocusKeyInfo(ProcessFocusKeyInfo *pfocusInfo)
{
    if (pfocusInfo->Initialized)
        return;
    pfocusInfo->PreviousKey = unkAD0;
    pfocusInfo->PreviousRect = unkAD4;
    pfocusInfo->ManualFocus = 0;
    FillTabableArray();
    pfocusInfo->CurFocusIdx = -1;
    pfocusInfo->CurFocused = LastFocused;
    if (pfocusInfo->CurFocused)
    {
        for (UPInt i = 0; i < unkAB8.size(); ++i)
        {
            if (unkAB8[i] == pfocusInfo->CurFocused)
            {
                pfocusInfo->CurFocusIdx = (int)i;
                break;
            }
        }
    }
    pfocusInfo->Initialized = true;
}

// Selects a tab stop or the nearest focus rectangle in the requested direction.
// FUNCTION: 0x00952940
void GFxMovieRoot::ProcessFocusKey(short key, GFxEvent::EventType event, const GFxSpecialKeysState &modifiers,
                                   ProcessFocusKeyInfo *info)
{
    if (event != GFxEvent::KeyDown)
        return;
    if (key != GFxKey::Tab)
    {
        if (!IsShowingRect && !info->ManualFocus)
            return;
        if (key != GFxKey::Left && key != GFxKey::Right && key != GFxKey::Up && key != GFxKey::Down)
            return;
    }

    InitFocusKeyInfo(info);
    int count = (int)unkAB8.size();
    if (key == GFxKey::Tab)
    {
        if (modifiers.IsShiftPressed())
        {
            if (--info->CurFocusIdx < 0)
                info->CurFocusIdx = count - 1;
        }
        else if (++info->CurFocusIdx >= count)
        {
            info->CurFocusIdx = 0;
        }
        SetDirtyFlag();
    }
    else if (info->CurFocusIdx > -1 && info->CurFocused &&
             (info->CurFocused->IsFocusRectEnabled() || AlwaysEnableFocusArrowKeys.IsTrue()))
    {
        GMatrix2D matrix = info->CurFocused->GetLevelMatrix();
        GRectF source = matrix.EncloseTransform(info->CurFocused->GetFocusRect());
        if (info->PreviousKey == key)
        {
            if (key == GFxKey::Up || key == GFxKey::Down)
            {
                source.Left = info->PreviousRect.Left;
                source.Right = info->PreviousRect.Right;
            }
            else if (key == GFxKey::Right || key == GFxKey::Left)
            {
                source.Top = info->PreviousRect.Top;
                source.Bottom = info->PreviousRect.Bottom;
            }
        }
        else
        {
            info->PreviousRect = source;
            info->PreviousKey = key;
        }
        GRectF best;
        if (key == GFxKey::Right || key == GFxKey::Left)
        {
            SetDirtyFlag();
            int index = info->CurFocusIdx;
            best.Left = best.Right = key == GFxKey::Right ? Float(INT_MAX) : Float(INT_MIN);
            best.Top = best.Bottom = Float(INT_MAX);
            bool foundProjected = false;
            if (count - 1 > 0)
            {
                int remaining = count - 1;
                do
                {
                    if (key == GFxKey::Right)
                        ++index;
                    else
                        --index;
                    if (index >= count)
                        index = 0;
                    else if (index < 0)
                        index = count - 1;
                    GPtr<GFxASCharacter> character = unkAB8[index];
                    GMatrix2D level;
                    character->GetLevelMatrix(&level);
                    GRectF rect = level.EncloseTransform(character->GetFocusRect());
                    bool projected = false;
                    if (key == GFxKey::Right)
                    {
                        if (rect.Intersects(GRectF(source.Right + 1.0, source.Top, FLT_MAX, source.Bottom)))
                            projected = true;
                    }
                    else
                    {
                        if (rect.Intersects(GRectF(FLT_MIN, source.Top, source.Left - 1.0, source.Bottom)))
                            projected = true;
                    }
                    if (projected)
                    {
                        if (!foundProjected)
                        {
                            info->CurFocusIdx = index;
                            best = rect;
                            foundProjected = true;
                            continue;
                        }
                    }
                    else if (foundProjected)
                        continue;
                    GPointF delta, previous;
                    if (key == GFxKey::Right)
                    {
                        GPointF origin(source.Right, source.Top + source.Height() * 0.5);
                        GPointF nextCenter(rect.Left + rect.Width() * 0.5, rect.Top + rect.Height() * 0.5);
                        GPointF oldCenter(best.Left + best.Width() * 0.5, best.Top + best.Height() * 0.5);
                        delta = nextCenter;
                        delta.x -= origin.x;
                        delta.y -= origin.y;
                        previous = oldCenter;
                        previous.x -= origin.x;
                        previous.y -= origin.y;
                        if (delta.x <= 0)
                            continue;
                    }
                    else
                    {
                        GPointF origin(source.Left, source.Top + source.Height() * 0.5);
                        GPointF nextCenter(rect.Right - rect.Width() * 0.5, rect.Top + rect.Height() * 0.5);
                        GPointF oldCenter(best.Right - best.Width() * 0.5, best.Top + best.Height() * 0.5);
                        delta = nextCenter;
                        delta.x -= origin.x;
                        delta.y -= origin.y;
                        previous = oldCenter;
                        previous.x -= origin.x;
                        previous.y -= origin.y;
                        if (delta.x >= 0)
                            continue;
                    }
                    const double candidateY = delta.y;
                    const double candidateX = delta.x;
                    const double previousY = previous.y;
                    const double previousX = previous.x;
                    if (candidateX * candidateX + candidateY * candidateY <
                        previousX * previousX + previousY * previousY)
                    {
                        info->CurFocusIdx = index;
                        best = rect;
                    }
                } while (--remaining);
            }
        }
        else if (key == GFxKey::Up || key == GFxKey::Down)
        {
            SetDirtyFlag();
            int index = info->CurFocusIdx;
            best.Bottom = best.Right = 0;
            best.Left = Float(INT_MAX);
            best.Top = key == GFxKey::Down ? Float(INT_MAX) : Float(INT_MIN);
            bool foundProjected = false;
            if (count - 1 > 0)
            {
                int remaining = count - 1;
                do
                {
                    if (key == GFxKey::Down)
                        ++index;
                    else
                        --index;
                    if (index >= count)
                        index = 0;
                    else if (index < 0)
                        index = count - 1;
                    GPtr<GFxASCharacter> character = unkAB8[index];
                    GMatrix2D level = character->GetLevelMatrix();
                    GRectF rect = level.EncloseTransform(character->GetFocusRect());
                    bool projected = false;
                    if (key == GFxKey::Down)
                    {
                        if (rect.Intersects(GRectF(source.Left, source.Bottom + 1.0, source.Right, FLT_MAX)))
                            projected = true;
                    }
                    else
                    {
                        if (rect.Intersects(GRectF(source.Left, FLT_MIN, source.Right, source.Top - 1.0)))
                            projected = true;
                    }
                    if (projected)
                    {
                        if (!foundProjected)
                        {
                            info->CurFocusIdx = index;
                            best = rect;
                            foundProjected = true;
                            continue;
                        }
                    }
                    else if (foundProjected)
                        continue;
                    // Ignore off-strip candidates that overlap the source only on the vertical axis.
                    if (!(((source.Top >= rect.Top && source.Top <= rect.Bottom) ||
                           (source.Top <= rect.Top && source.Bottom >= rect.Top)) &&
                          (source.Right < rect.Left || source.Left > rect.Right) && !projected))
                    {
                        GPointF delta, previous;
                        if (key == GFxKey::Up)
                        {
                            GPointF origin(source.Left + source.Width() * 0.5, source.Top);
                            GPointF nextCenter(rect.Left + rect.Width() * 0.5, rect.Bottom - rect.Height() * 0.5);
                            GPointF oldCenter(best.Left + best.Width() * 0.5, best.Bottom - best.Height() * 0.5);
                            delta = nextCenter;
                            delta.x -= origin.x;
                            delta.y -= origin.y;
                            previous = oldCenter;
                            previous.x -= origin.x;
                            previous.y -= origin.y;
                            if (delta.y >= 0)
                                continue;
                        }
                        else
                        {
                            GPointF origin(source.Left + source.Width() * 0.5, source.Bottom);
                            GPointF nextCenter(rect.Left + rect.Width() * 0.5, rect.Top + rect.Height() * 0.5);
                            GPointF oldCenter(best.Left + best.Width() * 0.5, best.Top + best.Height() * 0.5);
                            delta = nextCenter;
                            delta.x -= origin.x;
                            delta.y -= origin.y;
                            previous = oldCenter;
                            previous.x -= origin.x;
                            previous.y -= origin.y;
                            if (delta.y <= 0)
                                continue;
                        }
                        const double candidateY = delta.y;
                        const double candidateX = delta.x;
                        const double previousY = previous.y;
                        const double previousX = previous.x;
                        if (candidateX * candidateX + candidateY * candidateY <
                            previousX * previousX + previousY * previousY)
                        {
                            info->CurFocusIdx = index;
                            best = rect;
                        }
                    }
                } while (--remaining);
            }
        }
    }
    if (info->CurFocusIdx >= 0 && info->CurFocusIdx < count)
        info->CurFocused = unkAB8[info->CurFocusIdx];
    else
        info->CurFocused = 0;
}

// FUNCTION: 0x009533A0
void GFxMovieRoot::FinalizeProcessFocusKey(ProcessFocusKeyInfo *pfocusInfo)
{
    if (pfocusInfo && pfocusInfo->Initialized && unkAB5 && pfocusInfo->CurFocusIdx >= 0 &&
        pfocusInfo->CurFocusIdx < (int)unkAB8.size())
    {
        GFxASCharacter *pnewFocus = unkAB8[pfocusInfo->CurFocusIdx];
        unkAD0 = pfocusInfo->PreviousKey;
        unkAD4 = pfocusInfo->PreviousRect;
        QueueSetFocusTo(pnewFocus, 0, GFx_FocusMovedByKeyboard);
        // a text field shows its own cursor instead of the focus rectangle
        if (pnewFocus && pnewFocus->GetObjectType() == GASObjectInterface::Object_TextField)
            IsShowingRect = false;
        else
            IsShowingRect = true;
        DirtyFlag = true;
    }
}

// FUNCTION: 0x00953480
void GFxMovieRoot::ActivateFocusCapture()
{
    ProcessFocusKeyInfo focusInfo;
    ProcessFocusKey(GFxKey::Tab, GFxEvent::KeyDown, GFxSpecialKeysState(0), &focusInfo);
    FinalizeProcessFocusKey(&focusInfo);
}

// FUNCTION: 0x009534E0
void GFxMovieRoot::SetFocusTo(GFxASCharacter *ch)
{
    GPtr<GFxASCharacter> focused = LastFocused;
    if (focused == ch)
        return;
    if (focused && focused->GetParent() && !focused->OnLosingKeyboardFocus(ch, GFx_FocusMovedByKeyboard))
        return;
    TransferFocus(ch);
    if (ch)
        ch->OnGettingKeyboardFocus();
}

// FUNCTION: 0x009535A0
void GFxMovieRoot::SetKeyboardFocusTo(GFxASCharacter *ch)
{
    GPtr<GFxIMEManager> ime = GetIMEManager();
    if (ime)
    {
        GPtr<GFxASCharacter> previous = LastFocused;
        ch = ime->HandleFocus(this, previous, ch, 0);
    }
    if (ch && ch->GetObjectType() == GASObjectInterface::Object_TextField)
        IsShowingRect = false;
    else
        IsShowingRect = true;
    unkAD0 = 0;
    SetFocusTo(ch);
    if (IsShowingRect)
    {
        // no rectangle while the character or a parent is hidden
        GFxASCharacter *walk = ch;
        while (walk && walk->GetVisible())
            walk = walk->GetParent();
        IsShowingRect = (walk == 0);
    }
}

// FUNCTION: 0x009536C0
void GFxPlaceObject2::InitializeToAdd(const GFxCharPosInfo &posInfo)
{
    TagType = GFxTag_PlaceObject;
    Pos = posInfo;
}

// FUNCTION: 0x009536D0 std::ghash_set<GFxMovieRoot::StickyVarNode>::clear
template void GASStringHash<GFxMovieRoot::StickyVarNode *>::container::clear();

// From src/ThirdParty_Scaleform/0x00953720_FUN_00953720.cpp
// FUNCTION: 0x00953720 std::ghash_set::remove_alt
template void GASStringHash<GFxMovieRoot::StickyVarNode *>::container::remove_alt<GASString>(const GASString &);

// FUNCTION: 0x009537F0 std::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf>

// FUNCTION: 0x00953840 std::ghashset_entry::ghashset_entry

// FUNCTION: 0x00953890 std::ghash_set<GFxMovieRoot::StickyVarNode>::set_raw_capacity
template void GASStringHash<GFxMovieRoot::StickyVarNode *>::container::set_raw_capacity(size_t);

GFxMovieDef *GFxMovieRoot::GetMovieDef() const
{
    return pLevel0Def;
}

// FUNCTION: 0x009539F0 GFxMovieRoot::ReturnValueHolder::ResizeStringArray

// FUNCTION: 0x00953A10
GFxLoadQueueEntryMT::~GFxLoadQueueEntryMT()
{
    delete pQueueEntry;
}

// FUNCTION: 0x00953A30
GFxLoadQueueEntryMT_LoadMovie::GFxLoadQueueEntryMT_LoadMovie(GFxLoadQueueEntry *entry, GFxMovieRoot *root)
    : GFxLoadQueueEntryMT(entry, root), NewCharId(GFxCharacterDef::CharId_EmptyMovieClip), CharSwitched(false),
      BytesLoaded(0), FirstFrameLoaded(false)
{
    bool stripped = false;
    if (pQueueEntry->pCharacter)
    {
        pOldChar = pQueueEntry->pCharacter->ResolveCharacter(pMovieRoot);
        if (pOldChar)
            stripped = (pOldChar->GetResourceMovieDef()->GetSWFFlags() & GFxMovieInfo::SWF_Stripped) != 0;
        NewCharId = pOldChar->GetId();
    }
    else
    {
        SInt level = pQueueEntry->Level;
        if (level != -1)
        {
            GFxMovieRoot *movie = pMovieRoot;
            if (movie->GetLevelMovie(level))
                stripped = (movie->GetLevelMovie(level)->GetResourceMovieDef()->GetSWFFlags() &
                            GFxMovieInfo::SWF_Stripped) != 0;
            else if (movie->GetLevelMovie(0))
                stripped =
                    (movie->GetLevelMovie(0)->GetResourceMovieDef()->GetSWFFlags() & GFxMovieInfo::SWF_Stripped) != 0;
        }
    }
    pPreloadTask = *new GFxMoviePreloadTask(pMovieRoot, pQueueEntry->URL, stripped, entry->QueitOpen);
    pMovieRoot->GetTaskManager()->AddTask(pPreloadTask);
}

// FUNCTION: 0x00953BA0
GFxLoadQueueEntryMT_LoadMovie::~GFxLoadQueueEntryMT_LoadMovie()
{
}

// FUNCTION: 0x00953BF0
GFxLoadQueueEntryMT_LoadVars::GFxLoadQueueEntryMT_LoadVars(GFxLoadQueueEntry *pqueueEntry, GFxMovieRoot *pmovieRoot)
    : GFxLoadQueueEntryMT(pqueueEntry, pmovieRoot)
{
    pLoadStates = *new GFxLoadStates(pMovieRoot->pLevel0Def->pLoaderImpl, pMovieRoot->GetSharedImpl());
    GFxString level0Path;
    pMovieRoot->GetLevel0Path(&level0Path);
    pTask = *new GFxLoadVarsTask(pLoadStates, level0Path, pqueueEntry->URL);
    pMovieRoot->GetTaskManager()->AddTask(pTask);
}

// FUNCTION: 0x00953D20
GFxLoadQueueEntryMT_LoadVars::~GFxLoadQueueEntryMT_LoadVars()
{
}

// FUNCTION: 0x00953D60
GFxLoadQueueEntryMT_LoadXML::GFxLoadQueueEntryMT_LoadXML(GFxLoadQueueEntry *pqueueEntry, GFxMovieRoot *pmovieRoot)
    : GFxLoadQueueEntryMT(pqueueEntry, pmovieRoot)
{
    pLoadStates = *new GFxLoadStates(pMovieRoot->pLevel0Def->pLoaderImpl, pMovieRoot->GetSharedImpl());
    GFxString level0Path;
    pMovieRoot->GetLevel0Path(&level0Path);
    pTask = *new GFxLoadXMLTask(pLoadStates, level0Path, pqueueEntry->URL, pqueueEntry->XMLHolder);
    pMovieRoot->GetTaskManager()->AddTask(static_cast<GFxLoadXMLTask *>(pTask.GetPtr()));
}

// FUNCTION: 0x00953EB0
GFxLoadQueueEntryMT_LoadXML::~GFxLoadQueueEntryMT_LoadXML()
{
}

// FUNCTION: 0x00953EF0
GFxLoadQueueEntryMT_LoadCSS::GFxLoadQueueEntryMT_LoadCSS(GFxLoadQueueEntry *pqueueEntry, GFxMovieRoot *pmovieRoot)
    : GFxLoadQueueEntryMT(pqueueEntry, pmovieRoot)
{
    pLoadStates = *new GFxLoadStates(pMovieRoot->pLevel0Def->pLoaderImpl, pMovieRoot->GetSharedImpl());
    GFxString level0Path;
    pMovieRoot->GetLevel0Path(&level0Path);
    pTask = *new GFxLoadCSSTask(pLoadStates, level0Path, pqueueEntry->URL, pqueueEntry->CSSHolder);
    pMovieRoot->GetTaskManager()->AddTask(static_cast<GFxLoadCSSTask *>(pTask.GetPtr()));
}

// FUNCTION: 0x00954040
GFxLoadQueueEntryMT_LoadCSS::~GFxLoadQueueEntryMT_LoadCSS()
{
}

// FUNCTION: 0x00954080
void GFxMovieRoot::AddLoadQueueEntryMT(GFxLoadQueueEntry *pqueueEntry)
{
    GFxLoadQueueEntryMT *pentryMT = NULL;
    if (pqueueEntry->Type & GFxLoadQueueEntry::LTF_VarsFlag)
    {
        pentryMT = new GFxLoadQueueEntryMT_LoadVars(pqueueEntry, this);
    }
    else if (pqueueEntry->Type & GFxLoadQueueEntry::LTF_XMLFlag)
    {
        if (pqueueEntry->URL.GetLength())
        {
            pentryMT = new GFxLoadQueueEntryMT_LoadXML(pqueueEntry, this);
            if (pentryMT && pentryMT->pQueueEntry->XMLHolder.ASObj.ToObject())
            {
                GASObject *pxmlObj = pentryMT->pQueueEntry->XMLHolder.ASObj.ToObject();
                GFxLoadQueueEntryMT *pcur = pLoadQueueMTHead;
                while (pcur)
                {
                    pcur->pQueueEntry->CancelByXML(pxmlObj);
                    pcur = pcur->pNext;
                }
            }
        }
    }
    else if (pqueueEntry->Type & GFxLoadQueueEntry::LTF_CSSFlag)
    {
        if (pqueueEntry->URL.GetLength())
        {
            pentryMT = new GFxLoadQueueEntryMT_LoadCSS(pqueueEntry, this);
            if (pentryMT && pentryMT->pQueueEntry->CSSHolder.ASObj.ToObject())
            {
                GASObject *pcssObj = pentryMT->pQueueEntry->CSSHolder.ASObj.ToObject();
                GFxLoadQueueEntryMT *pcur = pLoadQueueMTHead;
                while (pcur)
                {
                    pcur->pQueueEntry->CancelByCSS(pcssObj);
                    pcur = pcur->pNext;
                }
            }
        }
    }
    else
    {
        pentryMT = new GFxLoadQueueEntryMT_LoadMovie(pqueueEntry, this);
        if (pentryMT)
        {
            GFxLoadQueueEntryMT *pcur = pLoadQueueMTHead;
            while (pcur)
            {
                if (pentryMT->pQueueEntry->pCharacter)
                    pcur->pQueueEntry->CancelByNamePath(pentryMT->pQueueEntry->pCharacter->GetNamePath());
                else
                    pcur->pQueueEntry->CancelByLevel(pentryMT->pQueueEntry->Level);
                pcur = pcur->pNext;
            }
        }
    }

    if (!pentryMT)
    {
        delete pqueueEntry;
        return;
    }

    if (pLoadQueueMTHead == NULL)
    {
        pLoadQueueMTHead = pentryMT;
    }
    else
    {
        GFxLoadQueueEntryMT *pcur = pLoadQueueMTHead;
        while (pcur->pNext != NULL)
            pcur = pcur->pNext;
        pcur->pNext = pentryMT;
        pentryMT->pPrev = pcur;
    }
}

// Resolves a target path and creates and attaches a variable load queue entry.
// From src/ThirdParty_Scaleform/0x009542A0_FUN_009542A0.cpp
// FUNCTION: 0x009542A0
void GFxMovieRoot::AddVarLoadQueueEntry(const char *ptarget, const char *purl, GFxLoadQueueEntry::LoadMethod method)
{
    GFxASCharacter *pch = FindTarget(pGlobalContext->CreateString(ptarget));
    GFxLoadQueueEntry *pentry = 0;
    SInt level = -1;
    if (pch)
    {
        GFxSprite *psprite = pch->ToSprite();
        if (psprite)
            level = psprite->GetLevel();
        if (level == -1)
            pentry = new GFxLoadQueueEntry(pch->GetCharacterHandle(), purl, method, true);
    }
    else
    {
        const char *ptail = "";
        level = ParseLevelName(ptarget, &ptail, pLevel0Movie->IsCaseSensitive());
        if (*ptail || level == -1)
            return;
    }
    if (level != -1)
        pentry = new GFxLoadQueueEntry(level, purl, method, true);
    if (pentry)
    {
        if (GetTaskManager())
            AddLoadQueueEntryMT(pentry);
        else
            AddLoadQueueEntry(pentry);
    }
}

// Image URLs (img://, imgps://) and loads without a task manager go through the
// synchronous queue; everything else is loaded on a task.
// FUNCTION: 0x00954470
void GFxMovieRoot::AddMovieLoadQueueEntry(GFxLoadQueueEntry *pentry)
{
    if (!pentry)
        return;
    bool imageUrl = false;
    if (pentry->URL.GetLength() > 0 && (pentry->URL[0] == 'i' || pentry->URL[0] == 'I'))
    {
        GFxString lower = pentry->URL.ToLower();
        if (lower.Substring(0, 6) == "img://" || lower.Substring(0, 8) == "imgps://")
            imageUrl = true;
    }
    if (pentry->URL.GetLength() > 0 && !imageUrl && GetTaskManager())
        AddLoadQueueEntryMT(pentry);
    else
        AddLoadQueueEntry(pentry);
}

// FUNCTION: 0x00954610
void GFxMovieRoot::AddVarLoadQueueEntry(GFxASCharacter *ptarget, const char *purl, GFxLoadQueueEntry::LoadMethod method)
{
    if (!ptarget)
        return;
    GFxSprite *psprite = ptarget->ToSprite();
    SInt level = -1;
    if (psprite)
        level = psprite->GetLevel();
    GFxLoadQueueEntry *pentry;
    if (level == -1)
        pentry = new GFxLoadQueueEntry(ptarget->GetCharacterHandle(), purl, method, true);
    else
        pentry = new GFxLoadQueueEntry(level, purl, method, true);
    if (pentry)
    {
        if (GetTaskManager())
            AddLoadQueueEntryMT(pentry);
        else
            AddLoadQueueEntry(pentry);
    }
}

// FUNCTION: 0x00954760
void GFxMovieRoot::AddVarLoadQueueEntry(GASLoadVarsObject *ploadVars, const char *purl,
                                        GFxLoadQueueEntry::LoadMethod method)
{
    GFxLoadQueueEntry *pentry = new GFxLoadQueueEntry(purl, method, true);
    if (!pentry)
        return;
    pentry->LoadVarsHolder.SetAsObject(ploadVars);
    if (GetTaskManager())
        AddLoadQueueEntryMT(pentry);
    else
        AddLoadQueueEntry(pentry);
}

// FUNCTION: 0x00954820
void GFxMovieRoot::AddCssLoadQueueEntry(GASObject *pcssobj, GFxASCSSFileLoader *pcssfileloader, const char *purl,
                                        GFxLoadQueueEntry::LoadMethod method)
{
    GFxLoadQueueEntry *pentry = new GFxLoadQueueEntry(purl, method);
    if (!pentry)
        return;
    pentry->Type = GFxLoadQueueEntry::LoadType(GFxLoadQueueEntry::LTF_CSSFlag);
    pentry->CSSHolder.ASObj.SetAsObject(pcssobj);
    pentry->CSSHolder.Loader = pcssfileloader;
    if (GetTaskManager())
        AddLoadQueueEntryMT(pentry);
    else
        AddLoadQueueEntry(pentry);
}

// A destination already typed with the convert bit asks for that type; otherwise
// the ActionScript value's own type decides. Strings live in pRetValHolder until
// the next call resets it.
// FUNCTION: 0x00954910
void GFxMovieRoot::ASValue2GFxValue(GASEnvironment *penv, const GASValue &value, GFxValue *pdestVal) const
{
    UInt type = pdestVal->GetType();
    if (type & GFxValue::VT_ConvertBit)
        type &= ~GFxValue::VT_ConvertBit;
    else
    {
        switch (value.GetType())
        {
        case GASValue::UNDEFINED:
            type = GFxValue::VT_Undefined;
            break;
        case GASValue::BOOLEAN:
            type = GFxValue::VT_Boolean;
            break;
        case GASValue::NULLTYPE:
            type = GFxValue::VT_Null;
            break;
        case GASValue::NUMBER:
        case GASValue::INTEGER:
            type = GFxValue::VT_Number;
            break;
        default:
            type = GFxValue::VT_String;
            break;
        }
    }
    switch (type)
    {
    case GFxValue::VT_Undefined:
        pdestVal->SetUndefined();
        break;
    case GFxValue::VT_Boolean:
        pdestVal->SetBoolean(value.ToBool(penv));
        break;
    case GFxValue::VT_Null:
        pdestVal->SetNull();
        break;
    case GFxValue::VT_Number:
        pdestVal->SetNumber(value.ToNumber(penv));
        break;
    case GFxValue::VT_String: {
        UInt slot = pRetValHolder->StringArrayPos++;
        if (pRetValHolder->StringArray.size() < pRetValHolder->StringArrayPos)
            pRetValHolder->ResizeStringArray(pRetValHolder->StringArrayPos);
        pRetValHolder->StringArray[slot] = value.ToString(penv);
        pdestVal->SetString(pRetValHolder->StringArray[slot].ToCStr());
        break;
    }
    case GFxValue::VT_StringW: {
        GASString text = value.ToString(penv);
        wchar_t *pbuffer = (wchar_t *)pRetValHolder->PreAllocateBuffer((text.GetLength() + 1) * sizeof(wchar_t));
        GUTF8Util::DecodeString(pbuffer, text.ToCStr());
        pdestVal->SetStringW(pbuffer);
        break;
    }
    }
}

// FUNCTION: 0x00954AD0
bool GFxMovieRoot::GetVariable(GFxValue *result, const char *name) const
{
    if (!pLevel0Movie || !result)
        return false;

    GFxDoublePrecisionGuard precision;
    GASEnvironment *env = pLevel0Movie->GetASEnvironment();
    GASString path = env->CreateString(name);
    pRetValHolder->ResetPos();
    pRetValHolder->ResizeStringArray(0);

    GASValue value;
    if (env->GetVariable(path, &value))
    {
        ASValue2GFxValue(env, value, result);
        return true;
    }
    return false;
}

// FUNCTION: 0x00954C20
bool GFxMovieRoot::GetVariableArray(SetArrayType type, const char *ppathToVar, UInt index, void *pdata, UInt count)
{
    if (!pLevel0Movie)
        return false;

    GFxDoublePrecisionGuard dpg;
    GASEnvironment *penv = pLevel0Movie->GetASEnvironment();
    GASString path = penv->CreateString(ppathToVar);
    GASValue val;
    if (penv->GetVariable(path, &val) && val.IsObject())
    {
        GASObject *pobj = val.ToObject(penv);
        if (pobj && pobj->GetObjectType() == GASObjectInterface::Object_Array)
        {
            GASArrayObject *parr = (GASArrayObject *)pobj;
            pRetValHolder->ResetPos();
            pRetValHolder->ResizeStringArray(0);
            UInt sz = (UInt)parr->GetSize();
            switch (type)
            {
            case SA_Int: {
                int *pvals = (int *)pdata;
                for (UInt i = 0, n = GTL::gmin(sz, count); i < n; ++i)
                {
                    GASValue *pval = parr->GetElementPtr(index + i);
                    if (pval)
                        pvals[i] = (int)pval->ToNumber(penv);
                    else
                        pvals[i] = 0;
                }
            }
            break;
            case SA_Float: {
                Float *pvals = (Float *)pdata;
                for (UInt i = 0, n = GTL::gmin(sz, count); i < n; ++i)
                {
                    GASValue *pval = parr->GetElementPtr(index + i);
                    if (pval)
                        pvals[i] = (Float)pval->ToNumber(penv);
                    else
                        pvals[i] = 0.0f;
                }
            }
            break;
            case SA_Double: {
                Double *pvals = (Double *)pdata;
                for (UInt i = 0, n = GTL::gmin(sz, count); i < n; ++i)
                {
                    GASValue *pval = parr->GetElementPtr(index + i);
                    if (pval)
                        pvals[i] = (Double)pval->ToNumber(penv);
                    else
                        pvals[i] = 0.0;
                }
            }
            break;
            case SA_Value: {
                GFxValue *pvals = (GFxValue *)pdata;
                for (UInt i = 0, n = GTL::gmin(sz, count); i < n; ++i)
                {
                    GASValue *pval = parr->GetElementPtr(index + i);
                    pvals[i].SetUndefined();
                    if (pval)
                        ASValue2GFxValue(penv, *pval, &pvals[i]);
                    else
                        pvals[i].SetUndefined();
                }
            }
            break;
            case SA_String: {
                const char **pvals = (const char **)pdata;
                UInt n = GTL::gmin(sz, count);
                pRetValHolder->ResizeStringArray(n);
                for (UInt i = 0; i < n; ++i)
                {
                    GASValue *pval = parr->GetElementPtr(index + i);
                    if (pval)
                    {
                        GASString str = pval->ToString(penv);
                        pvals[i] = str.ToCStr();
                        pRetValHolder->StringArray[pRetValHolder->StringArrayPos++] = str;
                    }
                    else
                        pvals[i] = 0;
                }
            }
            break;
            case SA_StringW: {
                const wchar_t **pvals = (const wchar_t **)pdata;
                UInt bufSize = 0;
                UInt n = GTL::gmin(sz, count);
                pRetValHolder->ResizeStringArray(n);
                for (UInt i = 0; i < sz; ++i)
                {
                    GASValue *pval = parr->GetElementPtr(index + i);
                    if (pval)
                    {
                        GASString str = pval->ToString(penv);
                        pRetValHolder->StringArray[i] = str;
                        bufSize += str.GetLength() + 1;
                    }
                }
                wchar_t *pbuf = (wchar_t *)pRetValHolder->PreAllocateBuffer(bufSize * sizeof(wchar_t));
                for (UInt i = 0; i < n; ++i)
                {
                    const char *pstr = pRetValHolder->StringArray[i].ToCStr();
                    wchar_t *pdst = pbuf;
                    UInt32 ch;
                    while ((ch = GUTF8Util::DecodeNextChar(&pstr)) != 0)
                    {
                        *pbuf++ = (wchar_t)ch;
                    }
                    *pbuf++ = 0;
                    pvals[i] = pdst;
                }
                pRetValHolder->ResizeStringArray(0);
            }
            break;
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00955100 std::garray_base<GFxMovieRoot::LevelInfo>::remove
template void GTL::garray_base<GFxMovieRoot::LevelInfo, GTL::garray<GFxMovieRoot::LevelInfo> >::remove(size_t);

#pragma inline_depth(0)

bool IsCharacterKeyboardFocused(const GFxMovieRoot &root, const GFxASCharacter *character)
{
    return root.IsKeyboardFocused(character);
}

#pragma inline_depth()

// From src/ThirdParty_Scaleform/0x00955160_FUN_00955160.cpp
// FUNCTION: 0x00955160 std::ghash_set<std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>::node_hashf> >::add<std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor> >
template void GASStringHash<GFxMovieRoot::StickyVarNode *>::container::add<
    GTL::ghash_node<GASString, GFxMovieRoot::StickyVarNode *, GASStringHashFunctor> >(
    const GTL::ghash_node<GASString, GFxMovieRoot::StickyVarNode *, GASStringHashFunctor> &, size_t);

// FUNCTION: 0x009552A0 GFxLoadQueueEntryMT::`scalar deleting destructor'

// FUNCTION: 0x009552C0 GFxLoadQueueEntryMT_LoadMovie::`scalar deleting destructor'

// FUNCTION: 0x009552E0 GFxLoadQueueEntryMT_LoadVars::`scalar deleting destructor'

// FUNCTION: 0x00955300 GFxLoadQueueEntryMT_LoadXML::`scalar deleting destructor'

// FUNCTION: 0x00955320 GFxLoadQueueEntryMT_LoadCSS::`scalar deleting destructor'

// FUNCTION: 0x00955340
bool GFxMovieRoot::SetLevelMovie(SInt level, GFxSprite *psprite)
{
    // Levels are kept sorted; a level already taken is refused.
    UInt i;
    for (i = 0; i < MovieLevels.size(); i++)
    {
        if (MovieLevels[i].Level >= level)
        {
            if (MovieLevels[i].Level == level)
                return false;
            break;
        }
    }

    LevelClipsChanged = true;
    LevelInfo info;
    info.Level = level;
    info.pSprite = psprite;
    MovieLevels.insert(i, info);
    psprite->OnInsertionAsLevel(level);

    if (level == 0)
    {
        pLevel0Movie = psprite;
        pLevel0Def = psprite->GetResourceMovieDef();
        pSharedState->SetDelegate(pLevel0Def->pSharedState);
        FrameTime = 1.0f / pLevel0Def->GetFrameRate();
        if (!ViewportSet)
        {
            GFxMovieDefImpl *pdef = psprite->GetResourceMovieDef();
            SetViewport(GViewport((SInt)pdef->GetWidth(), (SInt)pdef->GetHeight(), 0, 0, (SInt)pdef->GetWidth(),
                                  (SInt)pdef->GetHeight()));
        }
    }
    MouseSupportEnabled = true;
    return true;
}

// Creates and registers a movie load queue entry from a character or parsed level name.
// From src/ThirdParty_Scaleform/0x00955550_FUN_00955550.cpp
// FUNCTION: 0x00955550
void GFxMovieRoot::AddLoadQueueEntry(const char *ptarget, const char *purl, GASEnvironment *penv,
                                     GFxLoadQueueEntry::LoadMethod method, GASMovieClipLoader *pmovieClipLoader)
{
    GFxASCharacter *pch = penv ? penv->FindTarget(pGlobalContext->CreateString(ptarget))
                               : FindTarget(pGlobalContext->CreateString(ptarget));
    GFxLoadQueueEntry *pentry = 0;
    SInt level = -1;
    if (pch)
    {
        GFxSprite *psprite = pch->ToSprite();
        if (psprite)
            level = psprite->GetLevel();
        if (level == -1)
            pentry = new GFxLoadQueueEntry(pch->GetCharacterHandle(), purl, method);
    }
    else
    {
        const char *ptail = "";
        level = ParseLevelName(ptarget, &ptail, pLevel0Movie->IsCaseSensitive());
        if (*ptail || level == -1)
            return;
    }
    if (level != -1)
        pentry = new GFxLoadQueueEntry(level, purl, method);
    if (pentry)
    {
        pentry->MovieClipLoaderHolder.SetAsObject(reinterpret_cast<GASObject *>(pmovieClipLoader));
        AddMovieLoadQueueEntry(pentry);
    }
}

// FUNCTION: 0x00955770
void GFxMovieRoot::AddLoadQueueEntry(GFxASCharacter *ptarget, const char *purl, GFxLoadQueueEntry::LoadMethod method,
                                     GASMovieClipLoader *pmovieClipLoader)
{
    if (!ptarget)
        return;
    GFxLoadQueueEntry *pentry = 0;
    SInt level = -1;
    GFxSprite *psprite = ptarget->ToSprite();
    if (psprite)
        level = psprite->GetLevel();
    if (level == -1)
        pentry = new GFxLoadQueueEntry(ptarget->GetCharacterHandle(), purl, method);
    else
        pentry = new GFxLoadQueueEntry(level, purl, method);
    if (pentry)
    {
        pentry->MovieClipLoaderHolder.SetAsObject(pmovieClipLoader);
        AddMovieLoadQueueEntry(pentry);
    }
}

// FUNCTION: 0x009558B0
GFxSprite *GFxMovieRoot::CreateEmptySprite(GFxLoadStates *pls, SInt level)
{
    GFxResourceKey key = GFxMovieDataDef::CreateMovieFileKey("", 0, 0, 0, 0);
    GPtr<GFxMovieDataDef> pdataDef = *new GFxMovieDataDef(key, GFxMovieDataDef::MT_Empty, "");
    GPtr<GFxMovieDefImpl> pdefImpl;
    if (pdataDef)
    {
        pdataDef->InitEmptyMovieDef();
        pls->SetRelativePathForDataDef(pdataDef);
        pdefImpl = *new GFxMovieDefImpl(pdataDef, pls->GetBindStates(), pls->pLoaderImpl, 0,
                                        pSharedState->GetDelegate(), true);
    }
    if (!pdefImpl)
        return 0;
    GFxSprite *psprite = new GFxSprite(pdataDef, pdefImpl, this, 0, GFxResourceId(0x40000), true);
    psprite->SetLevel(level);
    SetLevelMovie(level, psprite);
    return psprite;
}

// FUNCTION: 0x009559F0
int GFxMovieRoot::AddIntervalTimer(GASIntervalTimer *timer)
{
    ++LastIntervalTimerId;
    timer->SetId(LastIntervalTimerId);
    IntervalTimers.push_back(timer);
    return LastIntervalTimerId;
}

// Deletes every sticky variable node and empties the hash (called from
// ~GFxMovieRoot 0x0095B470).
// FUNCTION: 0x00955A40
void GFxMovieRoot::ClearStickyVariables()
{
    GASStringHash<StickyVarNode *>::iterator ihashVar = StickyVariables.begin();
    for (; ihashVar != StickyVariables.end(); ++ihashVar)
    {
        StickyVarNode *nodeVar = ihashVar->second;
        while (nodeVar)
        {
            StickyVarNode *pVar = nodeVar;
            nodeVar = pVar->pNext;
            delete pVar;
        }
    }
    StickyVariables.clear();
}

// FUNCTION: 0x00955B00
void GFxMovieRoot::AddTopmostLevelCharacter(GFxCharacter *pch)
{
    UPInt count = TopmostLevelCharacters.size();
    for (UPInt i = 0; i < count; i++)
    {
        if (TopmostLevelCharacters[i] == pch)
            return;
    }
    TopmostLevelCharacters.push_back(pch);
}

// From src/ThirdParty_Scaleform/0x00955B90_FUN_00955B90.cpp
// FUNCTION: 0x00955B90 std::ghash<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf> >::get

// FUNCTION: 0x00955BD0 std::ghash_set<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf> >::clear

// From src/ThirdParty_Scaleform/0x00955C70_FUN_00955C70.cpp
// FUNCTION: 0x00955C70 std::ghash_set<std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>::node_hashf> >::add<std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>::node_ref>
template void GASStringHash<GFxMovieRoot::StickyVarNode *>::container::add<
    GTL::ghash_node<GASString, GFxMovieRoot::StickyVarNode *, GASStringHashFunctor>::node_ref>(
    const GTL::ghash_node<GASString, GFxMovieRoot::StickyVarNode *, GASStringHashFunctor>::node_ref &, size_t);

// FUNCTION: 0x00955E30
void GFxMovieRoot::LoadVars(GFxLoadQueueEntry *pentry, GFxLoadStates *pls, const GFxString &data, SInt fileLen)
{
    if (pentry->LoadVarsHolder.ToObject(NULL))
    {
        GASLoadVarsObject *ploadVars = static_cast<GASLoadVarsObject *>(pentry->LoadVarsHolder.ToObject(NULL));
        GASEnvironment *penv = pLevel0Movie->GetASEnvironment();
        GASString str = penv->CreateString(data);
        ploadVars->SetLoadedBytes(GASNumber(fileLen));
        ploadVars->NotifyOnData(penv, str);
    }
    else
    {
        GPtr<GFxASCharacter> ptarget;
        if (pentry->Level == -1)
            ptarget = pentry->pCharacter->ResolveCharacter(this);
        else
        {
            ptarget = GetLevelMovie(pentry->Level);
            if (!ptarget)
            {
                ptarget = *CreateEmptySprite(pls, pentry->Level);
                if (!ptarget)
                    return;
            }
        }
        if (ptarget->GetObjectType() == GASObjectInterface::Object_LoadVars)
            ((GASLoadVarsObject *)ptarget.GetPtr())->SetLoadedBytes(GASNumber(fileLen));
        GASLoadVarsProto::LoadVariables(pLevel0Movie->GetASEnvironment(), ptarget, data);
    }
}

// FUNCTION: 0x00955F90
GFxMovieRoot::ActionEntry *GFxMovieRoot::ActionQueueType::InsertEntry(Priority prio)
{
    ActionEntry *pentry = pFreeEntry;
    if (pentry)
    {
        pFreeEntry = pentry->pNextEntry;
        pentry->pNextEntry = 0;
        --FreeEntriesCount;
    }
    else
    {
        pentry = new ActionEntry;
        if (!pentry)
            return 0;
    }

    ActionQueueEntry &queue = Entries[prio];
    if (queue.pInsertEntry == 0)
    {
        pentry->pNextEntry = queue.pActionRoot;
        queue.pActionRoot = pentry;
    }
    else
    {
        pentry->pNextEntry = queue.pInsertEntry->pNextEntry;
        queue.pInsertEntry->pNextEntry = pentry;
    }
    queue.pInsertEntry = pentry;
    if (pentry->pNextEntry == 0)
        queue.pLastEntry = pentry;
    pentry->SessionId = CurrentSessionId;
    ++ModId;
    return pentry;
}

// FUNCTION: 0x00956050 GASIntervalTimer::~GASIntervalTimer

// FUNCTION: 0x009560D0
GFxMovieRoot::InvokeAliasInfo *GFxMovieRoot::ResolveInvokeAlias(const char *pstr)
{
    if (!pInvokeAliases || !pLevel0Movie)
        return 0;
    GASEnvironment *penv = pLevel0Movie->GetASEnvironment();
    return pInvokeAliases->get(penv->CreateString(pstr));
}

// FUNCTION: 0x00956140
void GFxMovieRoot::RemoveTopmostLevelCharacter(GFxCharacter *pch)
{
    UPInt count = TopmostLevelCharacters.size();
    for (UPInt i = 0; i < count; i++)
    {
        if (TopmostLevelCharacters[i] == pch)
        {
            TopmostLevelCharacters.remove(i);
            return;
        }
    }
}

// FUNCTION: 0x00956180
GFxTextAllocator *GFxMovieRoot::GetTextAllocator()
{
    if (!pTextAllocator)
        pTextAllocator = *new GFxTextAllocator();
    return pTextAllocator;
}

// FUNCTION: 0x00956200
GFxPlaceObject2::GFxPlaceObject2()
{
    TagType = GFxTag_End;
    Name = 0;
    PlaceType = Place_Add;
}

// FUNCTION: 0x00956260 GFxPlaceObject2::Execute

// FUNCTION: 0x00956280
GFxPlaceObject2::~GFxPlaceObject2()
{
    for (UPInt i = 0, n = EventHandlers.size(); i < n; i++)
        delete EventHandlers[i];
    EventHandlers.resize(0);
    if (Name)
        GFREE(Name);
}

// From src/ThirdParty_Scaleform/0x00956380_FUN_00956380.cpp
// FUNCTION: 0x00956380 std::ghash_set::set
template void GASStringHash<GFxMovieRoot::StickyVarNode *>::container::set<
    GTL::ghash_node<GASString, GFxMovieRoot::StickyVarNode *, GASStringHashFunctor>::node_ref>(
    const GTL::ghash_node<GASString, GFxMovieRoot::StickyVarNode *, GASStringHashFunctor>::node_ref &);

// FUNCTION: 0x009563F0 std::ghash_set<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf> >::set_raw_capacity

// FUNCTION: 0x00956590
bool GFxLoadQueueEntryMT_LoadVars::LoadFinished()
{
    GFxString data;
    SInt fileLen;
    bool succeeded;
    if (!pTask->GetData(&data, &fileLen, &succeeded))
        return false;
    if (!succeeded && pQueueEntry->LoadVarsHolder.GetType() == GASValue::OBJECT)
        pQueueEntry->LoadVarsHolder.DropRefs();
    pMovieRoot->LoadVars(pQueueEntry, pLoadStates, data, fileLen);
    return true;
}

#pragma inline_depth(1)

// FUNCTION: 0x00956640
void GFxMovieRoot::ProcessLoadVars(GFxLoadQueueEntry *pentry, GFxLoadStates *pls, const GFxString &level0Path)
{
    GFxString data;
    GFxLoadQueueEntry *original = (GFxLoadQueueEntry *volatile &)pentry;
    SInt fileLen = 0;
    if (original->URL.GetLength())
    {
        UInt locStorage[sizeof(GFxURLBuilder::LocationInfo) / sizeof(UInt)];
        GFxURLBuilder::LocationInfo *ploc =
            ::new (locStorage) GFxURLBuilder::LocationInfo(GFxURLBuilder::File_LoadVars, original->URL, level0Path);
        {
            GFxString fileName;
            pls->BuildURL(&fileName, *ploc);
            GPtr<GFile> pfile = *pls->OpenFile(fileName.ToCStr());
            if (pfile)
            {
                if (original->LoadVarsHolder.GetType() == GASValue::OBJECT)
                {
                    if (!GFx_ReadLoadVariables(pfile, &data, &fileLen))
                        original->LoadVarsHolder.DropRefs();
                }
                else
                    GFx_ReadLoadVariables(pfile, &data, &fileLen);
            }
        }
        ploc->~LocationInfo();
    }
    LoadVars(original, pls, data, fileLen);
}

#pragma inline_depth()

// FUNCTION: 0x00956780
void GFxMovieRoot::ActionQueueType::AddToFreeList(ActionEntry *pentry)
{
    pentry->ClearAction();
    // keep a bounded pool of spare entries
    if (FreeEntriesCount < 50)
    {
        pentry->pNextEntry = pFreeEntry;
        ++FreeEntriesCount;
        pFreeEntry = pentry;
    }
    else
        delete pentry;
}

// FUNCTION: 0x00956810
GFxMovieRoot::ActionQueueIterator::~ActionQueueIterator()
{
    if (pLastEntry)
        pActionQueue->AddToFreeList(pLastEntry);
}

// FUNCTION: 0x00956830
const GFxMovieRoot::ActionEntry *GFxMovieRoot::ActionQueueIterator::getNext()
{
    ActionQueueType *queue = pActionQueue;
    if (queue->ModId != ModId)
    {
        CurrentPrio = 0;
        ModId = queue->ModId;
    }

    ActionEntry *entry = queue->Entries[CurrentPrio].pActionRoot;
    while (!entry)
    {
        ++CurrentPrio;
        if (CurrentPrio >= AP_Count)
            break;
        entry = queue->Entries[CurrentPrio].pActionRoot;
    }
    if (entry)
    {
        if (entry == queue->Entries[CurrentPrio].pInsertEntry)
            queue->Entries[CurrentPrio].pInsertEntry = entry->pNextEntry;
        pActionQueue->Entries[CurrentPrio].pActionRoot = entry->pNextEntry;
        entry->pNextEntry = 0;
    }
    if (!pActionQueue->Entries[CurrentPrio].pActionRoot)
    {
        pActionQueue->Entries[CurrentPrio].pInsertEntry = 0;
        pActionQueue->Entries[CurrentPrio].pLastEntry = 0;
    }
    if (pLastEntry)
        pActionQueue->AddToFreeList(pLastEntry);
    pLastEntry = entry;
    return entry;
}

// FUNCTION: 0x009568F0
GFxMovieRoot::ActionQueueSessionIterator::ActionQueueSessionIterator(ActionQueueType *queue, UInt sessionId)
    : ActionQueueIterator(queue), SessionId(sessionId)
{
}

// Takes the next entry queued in this iterator's session, unlinking it.
// FUNCTION: 0x00956910
const GFxMovieRoot::ActionEntry *GFxMovieRoot::ActionQueueSessionIterator::getNext()
{
    ActionQueueType *queue = pActionQueue;
    if (queue->ModId != ModId)
    {
        CurrentPrio = 0;
        ModId = queue->ModId;
    }
    ActionEntry *pentry = 0;
    while (CurrentPrio < AP_Count)
    {
        int &prio = CurrentPrio;
        pentry = queue->Entries[prio].pActionRoot;
        ActionEntry *pprev = 0;
        while (pentry)
        {
            if (pentry->SessionId == SessionId)
            {
                if (!pprev)
                    queue->Entries[prio].pActionRoot = pentry->pNextEntry;
                else
                    pprev->pNextEntry = pentry->pNextEntry;
                if (!pentry->pNextEntry)
                    pActionQueue->Entries[CurrentPrio].pLastEntry = pprev;
                ActionEntry *&pinsert = pActionQueue->Entries[CurrentPrio].pInsertEntry;
                if (pentry == pinsert)
                {
                    if (!pentry->pNextEntry)
                        pinsert = pprev;
                    else
                        pinsert = pentry->pNextEntry;
                }
                pentry->pNextEntry = 0;
                goto found;
            }
            pprev = pentry;
            pentry = pentry->pNextEntry;
        }
        CurrentPrio = prio + 1;
    }
found:
    if (pLastEntry)
        pActionQueue->AddToFreeList(pLastEntry);
    pLastEntry = pentry;
    return pentry;
}

// FUNCTION: 0x009569D0
void GFxMovieRoot::DoActions()
{
    ActionQueueIterator iterator(&ActionQueue);
    const ActionEntry *entry = iterator.getNext();
    while (entry)
    {
        entry->Execute(this);
        entry = iterator.getNext();
    }
}

// FUNCTION: 0x00956A20
void GFxMovieRoot::SetViewport(const GViewport &view)
{
    const int top = Viewport.Top;
    const int width = Viewport.Width;
    const int height = Viewport.Height;
    const int left = Viewport.Left;
    const Float scale = Viewport.Scale;
    const Float aspect = Viewport.AspectRatio;

    ViewportSet = true;
    Viewport = view;
    const GRectF oldRect = VisibleFrameRect;
    UpdateViewport();

    if (oldRect.Left != VisibleFrameRect.Left || oldRect.Right != VisibleFrameRect.Right ||
        oldRect.Top != VisibleFrameRect.Top || oldRect.Bottom != VisibleFrameRect.Bottom ||
        (ViewScaleMode == SM_NoScale &&
         (width != Viewport.Width || height != Viewport.Height || left != Viewport.Left || top != Viewport.Top ||
          scale != Viewport.Scale || aspect != Viewport.AspectRatio)) ||
        (ViewScaleMode != SM_ExactFit &&
         (width != Viewport.Width || height != Viewport.Height || aspect != Viewport.AspectRatio)))
    {
        if (GetLevelMovie(0))
        {
            ActionEntry *action = InsertEmptyAction(AP_Frame);
            if (action)
                action->SetAction(GetLevelMovie(0), GASStageCtorFunction::NotifyOnResize);
        }
    }
}

// Updates the mouse cursor through the movie's script or platform fallback.
// From src/ThirdParty_Scaleform/0x00956C00_FUN_00956C00.cpp
// FUNCTION: 0x00956C00
void GFxMovieRoot::ChangeMouseCursorType(UInt mouseIndex, UInt newCursorType)
{
    GASEnvironment *penv = pLevel0Movie->GetASEnvironment();
    if (MouseCursorTypeOverridden && penv->CheckExtensions())
    {
        GASValue mouseObjVal;
        if (penv->GetGC()->pGlobal->GetMemberRaw(penv->GetSC(), penv->GetBuiltin(GASBuiltin_Mouse), &mouseObjVal))
        {
            GASObject *pmouseObj = mouseObjVal.ToObject(penv);
            if (pmouseObj)
            {
                GASValue methodVal;
                if (pmouseObj->GetMember(penv, penv->GetBuiltin(GASBuiltin_setCursorType), &methodVal))
                {
                    GASFunctionRef method = methodVal.ToFunction(penv);
                    if (!method.IsNull())
                    {
                        GASValue result;
                        penv->Push(Double(mouseIndex));
                        penv->Push(Double(newCursorType));
                        method.Invoke(GASFnCall(&result, mouseObjVal, penv, 2, penv->GetTopIndex()));
                        penv->Drop2();
                    }
                }
            }
        }
    }
    else if (newCursorType != MouseState[mouseIndex].CursorType)
    {
        GASMouseCtorFunction::SetCursorType(this, mouseIndex, newCursorType);
    }
    MouseState[mouseIndex].CursorType = newCursorType;
}

// FUNCTION: 0x00956DF0
void GFxMovieRoot::ShutdownTimers()
{
    UPInt count = IntervalTimers.size();
    for (UPInt i = 0; i < count; i++)
        delete IntervalTimers[i];
    IntervalTimers.clear();
}

// FUNCTION: 0x00956E80
bool GFxMovieRoot::Invoke(const char *name, GFxValue *result, const GFxValue *args, UInt count)
{
    if (!pLevel0Movie)
        return false;

    GFxDoublePrecisionGuard precision;
    GASValue value;
    GASEnvironment *env = pLevel0Movie->GetASEnvironment();
    for (int i = (int)count - 1; i >= 0; --i)
    {
        const GFxValue &arg = args[i];
        switch (arg.GetType())
        {
        case GFxValue::VT_Boolean:
            env->Push(arg.GetBool());
            break;
        case GFxValue::VT_Null:
            env->Push(GASValue::NULLTYPE);
            break;
        case GFxValue::VT_Number:
            env->Push(arg.GetNumber());
            break;
        case GFxValue::VT_String:
            env->Push(pGlobalContext->CreateString(arg.GetString()));
            break;
        case GFxValue::VT_StringW:
            env->Push(pGlobalContext->CreateString(arg.GetStringW()));
            break;
        default:
            env->Push(GASValue::UNDEFINED);
            break;
        }
    }

    InvokeAliasInfo *alias;
    bool ok;
    if (pInvokeAliases && (alias = ResolveInvokeAlias(name)) != 0)
        ok = InvokeAlias(name, *alias, &value, count);
    else
        ok = pLevel0Movie->Invoke(name, &value, count);

    env->Drop(count);
    if (ok && result)
    {
        pRetValHolder->ResetPos();
        ASValue2GFxValue(env, value, result);
    }
    return ok;
}

// FUNCTION: 0x009570E0
bool GFxMovieRoot::Invoke(const char *name, GFxValue *result, const char *format, ...)
{
    if (!pLevel0Movie)
        return false;

    GFxDoublePrecisionGuard precision;
    GASValue value;
    va_list args;
    va_start(args, format);
    InvokeAliasInfo *alias;
    bool ok;
    if (pInvokeAliases && (alias = ResolveInvokeAlias(name)) != 0)
        ok = InvokeAlias(name, *alias, &value, format, args);
    else
        ok = pLevel0Movie->InvokeArgs(name, &value, format, args);
    va_end(args);

    if (ok && result)
    {
        pRetValHolder->ResetPos();
        ASValue2GFxValue(pLevel0Movie->GetASEnvironment(), value, result);
    }
    return ok;
}

// FUNCTION: 0x009571D0
bool GFxMovieRoot::InvokeArgs(const char *name, GFxValue *result, const char *format, va_list args)
{
    if (pLevel0Movie)
    {
        GFxDoublePrecisionGuard precision;
        GASValue value;
        InvokeAliasInfo *alias;
        bool ok;
        if (pInvokeAliases && (alias = ResolveInvokeAlias(name)) != 0)
            ok = InvokeAlias(name, *alias, &value, format, args);
        else
            ok = pLevel0Movie->InvokeArgs(name, &value, format, args);

        if (ok && result)
        {
            pRetValHolder->ResetPos();
            ASValue2GFxValue(pLevel0Movie->GetASEnvironment(), value, result);
        }
        return ok;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x009572D0_GFxSwfEvent_Read.cpp
// FUNCTION: 0x009572D0
void GFxSwfEvent::Read(GFxStream *in, UInt32 flags)
{
    Event = GFxEventId(flags);
    UInt32 eventLength = in->ReadU32();
    if (Event.Id & GFxEventId::Event_KeyPress)
    {
        UByte keyCode = in->ReadU8();
        Event.KeyCode = keyCode;
        --eventLength;
        in->LogParse("---- GFxSwfEvent::Read -- Event_KeyPress found, key code is %d\n", Event.KeyCode);
    }
    if (in->IsVerboseParseAction())
    {
        in->LogParseAction("---- actions for event 0x%X (%s)\n", Event.Id,
                           GASStringBuiltinManager::GetBuiltinCStr(Event.GetFunctionNameBuiltinType()));
    }
    pActionOpData = *new GASActionBufferData();
    pActionOpData->Read(in);
    if (pActionOpData->GetLength() != eventLength)
    {
        in->LogError("Error: GFxSwfEvent::Read - EventLength = %d, but read %d\n", eventLength,
                     pActionOpData->GetLength());
        if (eventLength > pActionOpData->GetLength())
        {
            UInt32 diff = eventLength - pActionOpData->GetLength();
            for (UInt32 i = 0; i < diff; ++i)
                in->ReadU8();
        }
        else
        {
            in->SetPosition(in->Tell() - pActionOpData->GetLength() + eventLength);
        }
    }
}

// From src/ThirdParty_Scaleform/0x009574A0_GFxSwfEvent_AttachTo.cpp
// FUNCTION: 0x009574A0
void GFxSwfEvent::AttachTo(GFxASCharacter *ch) const
{
    if (pActionOpData && !pActionOpData->IsNull())
    {
        GTL::garray<GASWithStackEntry> emptyWithStack;
        GASEnvironment *penv = ch->GetASEnvironment();
        GPtr<GASActionBuffer> pbuff = *new GASActionBuffer(penv->GetSC(), pActionOpData);
        GASValue val(GASFunctionRef(*new GASAsFunctionObject(penv, pbuff, 0, pActionOpData->GetLength(), emptyWithStack,
                                                             GASActionBuffer::Exec_Event)));
        ch->SetEventHandlers(Event, val);
    }
}

// FUNCTION: 0x009575C0 GFxPlaceObject2::`scalar deleting destructor'

// Reads a placement tag and its optional transform, filters, and event actions.
// FUNCTION: 0x009575E0
void GFxPlaceObject2::Read(GFxStream *pin, GFxTagType tagType, UInt movieVersion)
{
    TagType = tagType;
    bool verboseParse = pin->IsVerboseParse();

    if (TagType == GFxTag_PlaceObject)
    {
        Pos.CharacterId = GFxResourceId(pin->ReadU16());
        Pos.Depth = pin->ReadU16();
        pin->ReadMatrix(&Pos.Matrix_1);
        if (verboseParse)
        {
            pin->LogParse("  CharId = %d\n  depth = %d\n  mat = \n", Pos.CharacterId.GetIdIndex(), Pos.Depth);
            pin->LogParseClass(Pos.Matrix_1);
        }
        if (pin->Tell() < pin->GetTagEndPosition())
        {
            pin->ReadCxformRgb(&Pos.ColorTransform);
            if (verboseParse)
            {
                pin->LogParse("  cxform:\n");
                pin->LogParseClass(Pos.ColorTransform);
            }
        }
    }
    else if (TagType == GFxTag_PlaceObject2 || TagType == GFxTag_PlaceObject3)
    {
        UByte hasMatrix, hasCxform, hasRatio, hasName, hasClipDepth;
        UByte placeFlags = pin->ReadU8();
        UByte placeFlags2 = 0;
        UByte hasChar = (placeFlags >> 1) & 1;
        UByte flagMove = placeFlags & 1;
        if (TagType == GFxTag_PlaceObject3)
            placeFlags2 = pin->ReadU8();

        Pos.Depth = pin->ReadU16();
        if (hasChar)
            Pos.CharacterId = GFxResourceId(pin->ReadU16());

        hasMatrix = placeFlags & 4;
        if (hasMatrix)
        {
            Pos.HasMatrix = true;
            pin->ReadMatrix(&Pos.Matrix_1);
        }
        hasCxform = placeFlags & 8;
        if (hasCxform)
        {
            Pos.HasCxform = true;
            pin->ReadCxformRgba(&Pos.ColorTransform);
        }
        hasRatio = placeFlags & 16;
        if (hasRatio)
            Pos.Ratio = (Float)(pin->ReadU16() / 65535.0);
        hasName = placeFlags & 32;
        if (hasName)
            Name = pin->ReadString();
        hasClipDepth = placeFlags & 64;
        if (hasClipDepth)
            Pos.ClipDepth = pin->ReadU16();

        if (verboseParse)
        {
            pin->LogParse("  depth = %d\n", Pos.Depth);
            if (placeFlags & 2)
                pin->LogParse("  char id = %d\n", Pos.CharacterId.GetIdIndex());
            if (hasMatrix)
            {
                pin->LogParse("  mat:\n");
                pin->LogParseClass(Pos.Matrix_1);
            }
            if (hasCxform)
            {
                pin->LogParse("  cxform:\n");
                pin->LogParseClass(Pos.ColorTransform);
            }
            if (hasRatio)
                pin->LogParse("  ratio: %f\n", Pos.Ratio);
            if (hasName)
                pin->LogParse("  name = %s\n", Name ? Name : "<null>");
            if (hasClipDepth)
                pin->LogParse("  ClipDepth = %d\n", Pos.ClipDepth);
        }

        if (placeFlags2 & 1)
        {
            GFxFilterDesc filters[GFxFilterDesc::MaxFilters];
            UInt numFilters = GFx_LoadFilters(pin, filters);
            if (numFilters)
            {
                if (!Pos.TextFilter)
                    Pos.TextFilter = *new GFxTextFilter;
                for (UInt i = 0; i < numFilters; i++)
                {
                    const GFxFilterDesc &filter = filters[i];
                    if ((filter.Flags & 0xF) == GFxFilterDesc::Filter_Blur)
                    {
                        Pos.TextFilter->BlurX = filter.BlurX;
                        Pos.TextFilter->BlurY = filter.BlurY;
                        Pos.TextFilter->BlurStrength = filter.Strength;
                    }
                    else if ((filter.Flags & 0xF) == GFxFilterDesc::Filter_DropShadow ||
                             (filter.Flags & 0xF) == GFxFilterDesc::Filter_Glow)
                    {
                        Pos.TextFilter->ShadowFlags = UInt8(filter.Flags & 0xF0);
                        Pos.TextFilter->ShadowBlurX = filter.BlurX;
                        Pos.TextFilter->ShadowBlurY = filter.BlurY;
                        Pos.TextFilter->ShadowStrength = filter.Strength;
                        Pos.TextFilter->ShadowAlpha = filter.Color.GetAlpha();
                        Pos.TextFilter->ShadowAngle = filter.Angle;
                        Pos.TextFilter->ShadowDistance = filter.Distance;
                        Pos.TextFilter->ShadowOffsetX = 0;
                        Pos.TextFilter->ShadowOffsetY = 0;
                        Pos.TextFilter->ShadowColor = filter.Color;
                        Pos.TextFilter->UpdateShadowOffset();
                    }
                }
            }
        }
        if (placeFlags2 & 2)
        {
            UByte blendMode = pin->ReadU8();
            if (verboseParse)
                pin->LogParse("  blend mode = %d\n", blendMode);
            if (blendMode < 1 || blendMode > 14)
                blendMode = 1;
            Pos.BlendMode = (GRenderer::BlendType)blendMode;
        }
        if (placeFlags2 & 4)
            pin->ReadU8();

        if (placeFlags & 128)
        {
            pin->ReadU16();
            bool u32Flags = movieVersion >= 6 || TagType == GFxTag_PlaceObject3;
            UInt32 allFlags = u32Flags ? pin->ReadU32() : pin->ReadU16();
            if (verboseParse)
                pin->LogParse("  actions: flags = 0x%X\n", allFlags);
            for (;;)
            {
                pin->Align();
                UInt32 thisFlags = u32Flags ? pin->ReadU32() : pin->ReadU16();
                if (!thisFlags)
                    break;
                GFxSwfEvent *ev = new GFxSwfEvent;
                ev->Read(pin, thisFlags);
                EventHandlers.push_back(ev);
            }
        }

        if (hasChar && flagMove)
        {
            PlaceType = Place_Replace;
            if (verboseParse)
                pin->LogParse("    * (replace)\n");
        }
        else if (flagMove)
        {
            PlaceType = Place_Move;
            if (verboseParse)
                pin->LogParse("    * (move)\n");
        }
        else if (hasChar)
            PlaceType = Place_Add;
    }
}

// FUNCTION: 0x00957D40 std::ghash_set<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf> >::add<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor> >

// Removes one or all entries and stops their associated objects.
// From src/ThirdParty_Scaleform/0x00957E90_FUN_00957E90.cpp
// FUNCTION: 0x00957E90
bool GFxMovieRoot::ReleaseLevelMovie(SInt level)
{
    if (level == 0)
    {
        CurrentDragState.pCharacter = 0;
        ShutdownTimers();
        while (MovieLevels.size() != 0)
        {
            GFxSprite *psprite = MovieLevels[MovieLevels.size() - 1].pSprite;
            psprite->OnEventUnload();
            DoActions();
            psprite->ForceShutdown();
            MovieLevels.remove(MovieLevels.size() - 1);
        }
        pLevel0Movie = 0;
        FrameTime = 0.0833333358168602f;
        LevelClipsChanged = true;
        return true;
    }

    for (UPInt i = 0; i < MovieLevels.size(); ++i)
    {
        if (MovieLevels[i].Level == level)
        {
            GPtr<GFxSprite> psprite = MovieLevels[i].pSprite;
            psprite->OnEventUnload();
            DoActions();
            psprite->ForceShutdown();
            MovieLevels.remove(i);
            LevelClipsChanged = true;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00957FD0
void GFxMovieRoot::ActionQueueType::Clear()
{
    ActionQueueIterator drain(this);
    while (drain.getNext() != 0)
    {
    }
}

// FUNCTION: 0x00958000
void GFxMovieRoot::DoActionsForSession(UInt sessionId)
{
    ActionQueueSessionIterator iterator(&ActionQueue, sessionId);
    const ActionEntry *entry = iterator.getNext();
    while (entry)
    {
        entry->Execute(this);
        entry = iterator.getNext();
    }
}

// FUNCTION: 0x00958050
void GFxMovieRoot::CheckMouseCursorType(UInt mouseIndex, GFxASCharacter *ptopMouseCharacter)
{
    if (MouseState[mouseIndex].IsTopmostEntityChanged())
    {
        UInt cursorType = 0;
        if (ptopMouseCharacter)
            cursorType = ptopMouseCharacter->GetCursorType();
        ChangeMouseCursorType(mouseIndex, cursorType);
    }
}

// FUNCTION: 0x00958090
void GFxMovieRoot::AddStickyVariable(const GASString &fullPath, const GASValue &val, SetVarType setType)
{
    GASStringContext sc(pGlobalContext, 8);
    GASString path(sc.GetBuiltin(GASBuiltin_empty_));
    GASString var(sc.GetBuiltin(GASBuiltin_empty_));
    if (!GASEnvironment::ParsePath(&sc, fullPath, &path, &var))
    {
        if (var.IsEmpty())
            return;
        path = sc.GetBuiltin(GASBuiltin__level0);
    }
    else
    {
        bool isLevel = false;
        if (path.GetSize() >= 5)
        {
            if (memcmp(path.ToCStr(), "_root", 5) == 0)
            {
                path = sc.GetBuiltin(GASBuiltin__level0) + path.Substring(5, path.GetLength());
            }
            if (memcmp(path.ToCStr(), "_level", 6) == 0)
                isLevel = true;
        }
        if (!isLevel)
            path = sc.GetBuiltin(GASBuiltin__level0dot_) + path;
    }

    StickyVarNode *pnode = 0;
    StickyVarNode *phead = 0;
    if (StickyVariables.get(path, &phead) && phead)
    {
        pnode = phead;
        while (pnode)
        {
            if (pnode->Name == var)
            {
                pnode->Value = val;
                if (!pnode->Permanent)
                    pnode->Permanent = (setType == SV_Permanent);
                return;
            }
            pnode = pnode->pNext;
        }
        pnode = new StickyVarNode(var, val, setType == SV_Permanent);
        if (pnode)
        {
            pnode->pNext = phead->pNext;
            phead->pNext = pnode;
        }
    }
    else
    {
        pnode = new StickyVarNode(var, val, setType == SV_Permanent);
        if (pnode)
            StickyVariables.set(path, pnode);
    }
}

// From src/ThirdParty_Scaleform/0x00958480_FUN_00958480.cpp
// FUNCTION: 0x00958480
void GFxMovieRoot::ResolveStickyVariables(GFxASCharacter *pcharacter)
{
    const GASString &path = pcharacter->GetCharacterHandle()->GetNamePath();
    StickyVarNode *pnode = 0;
    if (!StickyVariables.get(path, &pnode))
        return;

    StickyVarNode *poldHead = pnode;
    StickyVarNode *pnewHead = 0;
    StickyVarNode *pnewTail = 0;

    while (pnode)
    {
        pcharacter->SetMember(pcharacter->GetASEnvironment(), pnode->Name, pnode->Value);

        StickyVarNode *pnext = pnode->pNext;
        if (pnode->Permanent)
        {
            if (!pnewHead)
                pnewHead = pnewTail = pnode;
            else
            {
                pnewTail->pNext = pnode;
                pnewTail = pnode;
            }
            pnode->pNext = 0;
        }
        else
        {
            delete pnode;
        }
        pnode = pnext;
    }

    if (pnewHead)
    {
        if (pnewHead != poldHead)
            StickyVariables.set(path, pnewHead);
    }
    else
    {
        StickyVariables.remove(path);
    }
}

// From src/ThirdParty_Scaleform/0x009585D0_FUN_009585D0.cpp
// FUNCTION: 0x009585D0
void GFxPlaceObject2::Read(GFxLoadProcess *p, GFxTagType tagType)
{
    GFxStream *pin = p->GetStream();
    Read(pin, tagType, p->GetVersion());
}

// FUNCTION: 0x00958600 std::ghash_set::add

// FUNCTION: 0x00958780
bool GFxLoadQueueEntryMT_LoadMovie::LoadFinished()
{
    if (pQueueEntry->Canceled)
        return true;

    if (!pPreloadTask->IsDone())
        return false;

    if (pQueueEntry->pCharacter && !pOldChar)
        return true;

    GFxSprite *prootMovie = pMovieRoot->GetLevelMovie(0);
    if (!prootMovie)
        return true;

    GASEnvironment *penv = prootMovie->GetASEnvironment();
    GASMovieClipLoader *pmovieClipLoader = (GASMovieClipLoader *)pQueueEntry->MovieClipLoaderHolder.ToObject(penv);
    bool checkExtensions = penv->CheckExtensions();

    GFxMovieDefImpl *pmovieDef = pPreloadTask->GetMoiveDefImpl();
    if (!pmovieDef)
    {
        if (pQueueEntry->pCharacter)
        {
            GFxASCharacter *pparent = pOldChar->GetParent();
            if (!pparent)
                return true;

            GFxCharacterCreateInfo ccinfo = pparent->GetResourceMovieDef()->GetCharacterCreateInfo(
                GFxResourceId(GFxCharacterDef::CharId_EmptyMovieClip));
            GPtr<GFxASCharacter> pnewChar =
                *(GFxASCharacter *)ccinfo.pCharDef->CreateCharacterInstance(pparent, NewCharId, ccinfo.pBindDefImpl);
            pnewChar->SetCreateFrame(pOldChar->GetCreateFrame());
            pnewChar->SetDepth(pOldChar->GetDepth());
            if (!pOldChar->HasInstanceBasedName())
                pnewChar->SetName(pOldChar->GetName());
            pparent->ReplaceChildCharacterOnLoad(pOldChar, pnewChar);
            pOldChar = pnewChar;
        }
        else if (pQueueEntry->Level != -1)
        {
            pOldChar = pMovieRoot->GetLevelMovie(pQueueEntry->Level);
        }

        if (pmovieClipLoader)
            pmovieClipLoader->NotifyOnLoadError(penv, pOldChar, "URLNotFound", 0);
        if (pQueueEntry->Level != -1)
            pMovieRoot->ReleaseLevelMovie(pQueueEntry->Level);
        return true;
    }

    if (!CharSwitched)
    {
        GFxASCharacter *pparent = NULL;
        if (pQueueEntry->Level != -1)
        {
            pMovieRoot->ReleaseLevelMovie(pQueueEntry->Level);
            NewCharId = GFxResourceId(0x40000);
        }
        else if (pQueueEntry->pCharacter)
        {
            pparent = pOldChar->GetParent();
            if (!pparent)
                return true;
        }

        GPtr<GFxSprite> pnewChar =
            *new GFxSprite(pmovieDef->GetDataDef(), pmovieDef, pMovieRoot, pparent, NewCharId, true);
        pnewChar->SetPlayState(GFxMovie::Stopped);
        if (!checkExtensions)
            pnewChar->SetNoAdvanceLocalFlag();

        if (pQueueEntry->pCharacter)
        {
            pnewChar->SetCreateFrame(pOldChar->GetCreateFrame());
            pnewChar->SetDepth(pOldChar->GetDepth());
            if (!pOldChar->HasInstanceBasedName())
                pnewChar->SetName(pOldChar->GetName());
            pparent->ReplaceChildCharacter(pOldChar, pnewChar);
        }
        else
        {
            pnewChar->SetLevel(pQueueEntry->Level);
            pMovieRoot->SetLevelMovie(pQueueEntry->Level, pnewChar);
            pMovieRoot->LevelClipsChanged = false;
        }

        pOldChar = pnewChar;
        if (pmovieClipLoader)
        {
            pmovieClipLoader->NotifyOnLoadStart(penv, pOldChar);
            BytesLoaded = pmovieDef->GetBytesLoaded();
            pmovieClipLoader->NotifyOnLoadProgress(penv, pOldChar, BytesLoaded, pmovieDef->GetFileBytes());
        }
        CharSwitched = true;
    }

    if (BytesLoaded != pmovieDef->GetBytesLoaded() && pmovieClipLoader)
    {
        BytesLoaded = pmovieDef->GetBytesLoaded();
        pmovieClipLoader->NotifyOnLoadProgress(penv, pOldChar, BytesLoaded, pmovieDef->GetFileBytes());
    }

    if (checkExtensions && !FirstFrameLoaded &&
        (pmovieDef->pBindData->GetBindStateFlags() & GFxMovieDefImpl::BSF_Frame1Loaded))
    {
        GFxSprite *ptarget =
            (pQueueEntry->Level == -1) ? (GFxSprite *)pOldChar.GetPtr() : pMovieRoot->GetLevelMovie(pQueueEntry->Level);
        if (ptarget)
        {
            ptarget->SetPlayState(GFxMovie::Playing);
            ptarget->SetRootNodeLoadingStat(pmovieDef->GetBytesLoaded(), pmovieDef->GetLoadingFrame());
            ptarget->ExecuteFrame0Events();
            pMovieRoot->DoActions();
            if (pmovieClipLoader)
                pmovieClipLoader->NotifyOnLoadInit(penv, ptarget);
        }
        FirstFrameLoaded = true;
    }

    if ((pmovieDef->pBindData->GetBindState() & (GFxMovieDefImpl::BS_InProgress | GFxMovieDefImpl::BS_Finished)) >=
        GFxMovieDefImpl::BS_Finished)
    {
        if (pmovieDef->pBindData->GetBindState() & GFxMovieDefImpl::BS_Finished)
        {
            GFxSprite *ptarget;
            if (pQueueEntry->Level == -1)
            {
                ptarget = (GFxSprite *)pOldChar.GetPtr();
                pMovieRoot->ResolveStickyVariables(ptarget);
            }
            else
            {
                ptarget = pMovieRoot->GetLevelMovie(pQueueEntry->Level);
            }
            if (ptarget)
            {
                if (!checkExtensions)
                    ptarget->ClearNoAdvanceLocalFlag();
                if (pmovieClipLoader)
                    pmovieClipLoader->NotifyOnLoadComplete(penv, ptarget, 0);
                if (!FirstFrameLoaded)
                {
                    ptarget->SetPlayState(GFxMovie::Playing);
                    ptarget->SetRootNodeLoadingStat(pmovieDef->GetBytesLoaded(), pmovieDef->GetLoadingFrame());
                    ptarget->ExecuteFrame0Events();
                    pMovieRoot->DoActions();
                    if (pmovieClipLoader)
                        pmovieClipLoader->NotifyOnLoadInit(penv, ptarget);
                }
                FirstFrameLoaded = true;
            }
        }
        else if (pmovieClipLoader)
        {
            if (pmovieDef->GetLoadState() == GFxMovieDataDef::LS_LoadError)
                pmovieClipLoader->NotifyOnLoadError(penv, pOldChar, "Error", 0);
            else
                pmovieClipLoader->NotifyOnLoadError(penv, pOldChar, "Canceled", 0);
        }
        return true;
    }

    return false;
}

// FUNCTION: 0x00958CE0
void GFxMovieRoot::ProcessLoadMovieClip(GFxLoadQueueEntry *pentry, GFxLoadStates *pls, const GFxString &level0Path)
{
    GFxString urlStr(pentry->URL), urlStrGfx;
    GPtr<GFxASCharacter> poldChar;
    GFxASCharacter *pparent = 0;
    GFxResourceId newCharId(GFxCharacterDef::CharId_EmptyMovieClip);

    GFxLog *plog = pls->GetLog();
    UInt loadFlags = pLevel0Def->GetLoadFlags();

    GPtr<GFxMovieDefImpl> pdefImpl;
    GPtr<GFxSprite> pnewChar;

    bool stripped = false;

    if (pentry->pCharacter)
    {
        if (!(poldChar = pentry->pCharacter->ResolveCharacter(this)))
            return;
        if ((pparent = poldChar->GetParent()) == 0)
            return;
        stripped = (poldChar->GetResourceMovieDef()->GetSWFFlags() & GFxMovieInfo::SWF_Stripped) != 0;
        newCharId = poldChar->GetId();
    }
    else if (pentry->Level != -1)
    {
        if (GetLevelMovie(pentry->Level))
            stripped =
                (GetLevelMovie(pentry->Level)->GetResourceMovieDef()->GetSWFFlags() & GFxMovieInfo::SWF_Stripped) != 0;
        else if (GetLevelMovie(0))
            stripped = (GetLevelMovie(0)->GetResourceMovieDef()->GetSWFFlags() & GFxMovieInfo::SWF_Stripped) != 0;

        ReleaseLevelMovie(pentry->Level);
        newCharId = GFxResourceId(GFxResourceId::InvalidId);
    }
    else
    {
        return;
    }

    UInt fileLength = 0;
    if (stripped)
        urlStrGfx = GFx_MakeGfxUrl(urlStr);

    if (urlStr.GetLength())
    {
        bool bilinear = false;
        bool isImage = false;
        if (urlStr[0] == 'i' || urlStr[0] == 'I')
        {
            GFxString lurl = urlStr.ToLower();
            if (lurl.Substring(0, 6) == "img://")
            {
                bilinear = true;
                isImage = true;
            }
            else if (lurl.Substring(0, 8) == "imgps://")
            {
                isImage = true;
            }
        }

        if (isImage)
        {
            GPtr<GFxImageLoader> pimageLoader = pSharedState->GetImageLoader();
            GPtr<GFxImageResource> pimageRes = *GFxLoaderImpl::LoadMovieImage(urlStr.ToCStr(), pimageLoader, plog);
            if (pimageRes)
                pdefImpl = *CreateImageMovieDef(pimageRes, bilinear, urlStr.ToCStr(), pls);
            else if (plog)
                plog->LogScriptWarning("LoadMovieImageCallback failed to load image \"%s\"\n", urlStr.ToCStr());
        }
        else
        {
            UInt lf = loadFlags | GFxLoader::LoadImageFiles | GFxLoader::LoadWaitCompletion;
            if (pentry->QueitOpen)
                lf |= GFxLoader::LoadQuietOpen;

            if (urlStrGfx.GetLength() > 0)
            {
                GFxURLBuilder::LocationInfo loc(GFxURLBuilder::File_LoadMovie, urlStrGfx, level0Path);
                pdefImpl = *GFxLoaderImpl::CreateMovie_LoadState(pls, loc, lf);
            }
            if (!pdefImpl)
            {
                GFxURLBuilder::LocationInfo loc(GFxURLBuilder::File_LoadMovie, urlStr, level0Path);
                pdefImpl = *GFxLoaderImpl::CreateMovie_LoadState(pls, loc, lf);
            }
            if (pdefImpl)
                fileLength = pdefImpl->GetFileBytes();
            else if (plog && !pentry->QueitOpen)
                plog->LogScriptWarning("Error loading URL \"%s\"\n", urlStr.ToCStr());
        }

        if (pdefImpl)
            pnewChar = *new GFxSprite(pdefImpl->GetDataDef(), pdefImpl, this, pparent, newCharId, true);
    }

    bool loadSuccess = (pnewChar.GetPtr() != 0);

    if (pentry->Level == -1)
    {
        if (!pnewChar)
        {
            GFxCharacterCreateInfo ccinfo = pparent->GetResourceMovieDef()->GetCharacterCreateInfo(
                GFxResourceId(GFxCharacterDef::CharId_EmptyMovieClip));
            pnewChar = *static_cast<GFxSprite *>(
                ccinfo.pCharDef->CreateCharacterInstance(pparent, newCharId, ccinfo.pBindDefImpl));
        }
        if (pnewChar)
        {
            pnewChar->SetCreateFrame(poldChar->GetCreateFrame());
            pnewChar->SetDepth(poldChar->GetDepth());
            if (!poldChar->HasInstanceBasedName())
                pnewChar->SetName(poldChar->GetName());
            pparent->ReplaceChildCharacter(poldChar, pnewChar);
            ResolveStickyVariables(pnewChar);
        }
    }
    else
    {
        if (pnewChar)
        {
            pnewChar->SetLevel(pentry->Level);
            SetLevelMovie(pentry->Level, pnewChar);
            LevelClipsChanged = false;
            ResolveStickyVariables(pnewChar);
        }
        if (!pLevel0Movie && plog)
        {
            plog->LogScriptWarning("_level0 unloaded - no further playback possible\n");
            return;
        }
    }

    GASEnvironment *penv = pLevel0Movie->GetASEnvironment();
    GASMovieClipLoader *pmcl = static_cast<GASMovieClipLoader *>(pentry->MovieClipLoaderHolder.ToObject(penv));
    if (loadSuccess)
    {
        if (pmcl)
        {
            pmcl->NotifyOnLoadStart(penv, pnewChar);
            pmcl->NotifyOnLoadProgress(penv, pnewChar, fileLength, fileLength);
            pmcl->NotifyOnLoadComplete(penv, pnewChar, 0);
        }
        pnewChar->ExecuteFrame0Events();
        DoActions();
        if (pmcl)
            pmcl->NotifyOnLoadInit(penv, pnewChar);
    }
    else
    {
        if (pmcl)
        {
            if (urlStr.GetLength())
                pmcl->NotifyOnLoadError(penv, pnewChar, "URLNotFound", 0);
            else
                pmcl->NotifyOnLoadError(penv, pnewChar, "Unknown error", 0);
        }
    }
}

// The synchronous queue is drained first; finished task loads are unlinked only
// once every movie preload is done.
// FUNCTION: 0x00959390
void GFxMovieRoot::ProcessLoadQueue()
{
    while (pLoadQueueHead)
    {
        GFxLoadQueueEntry *pentry = pLoadQueueHead;
        pLoadQueueHead = pentry->pNext;
        GPtr<GFxLoadStates> pls = *new GFxLoadStates(pLevel0Def->pLoaderImpl, pSharedState);
        GFxString level0Path;
        GetLevel0Path(&level0Path);
        if (pentry->Type & GFxLoadQueueEntry::LTF_VarsFlag)
            ProcessLoadVars(pentry, pls, level0Path);
        else if (pentry->Type & GFxLoadQueueEntry::LTF_XMLFlag)
            ProcessLoadXML(pentry, pls, level0Path);
        else if (pentry->Type & GFxLoadQueueEntry::LTF_CSSFlag)
            ProcessLoadCSS(pentry, pls, level0Path);
        else
            ProcessLoadMovieClip(pentry, pls, level0Path);
        delete pentry;
    }

    GFxLoadQueueEntryMT *pentryMT;
    for (pentryMT = pLoadQueueMTHead; pentryMT; pentryMT = pentryMT->pNext)
    {
        if (!pentryMT->IsPreloadingFinished())
            return;
    }
    pentryMT = pLoadQueueMTHead;
    while (pentryMT)
    {
        if (pentryMT->LoadFinished())
        {
            GFxLoadQueueEntryMT *pnext = pentryMT->pNext;
            if (pnext)
                pnext->pPrev = pentryMT->pPrev;
            if (pentryMT->pPrev)
                pentryMT->pPrev->pNext = pnext;
            if (pLoadQueueMTHead == pentryMT)
                pLoadQueueMTHead = pnext;
            delete pentryMT;
            pentryMT = pnext;
        }
        else
            pentryMT = pentryMT->pNext;
    }
}

// FUNCTION: 0x00959520
GFxMovieRoot::ActionQueueType::~ActionQueueType()
{
    Clear();
    ActionEntry *pentry = pFreeEntry;
    while (pentry)
    {
        ActionEntry *pnext = pentry->pNextEntry;
        delete pentry;
        pentry = pnext;
    }
}

// FUNCTION: 0x00959590
Float GFxMovieRoot::Advance(Float deltaT, UInt frameCatchUpCount)
{
    if (!MovieLevels.size())
        return pLevel0Def ? (1.0f / pLevel0Def->GetFrameRate()) : 0.0f;

    GFxDoublePrecisionGuard precisionGuard;

    if (deltaT < 0.0f)
        deltaT = 0.0f;

    AdvanceCalled = true;

    GPtr<GFxActionControl> pac;
    GFxState *pstates[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    static const GFxState::StateType stateQuery[9] = {GFxState::State_UserEventHandler,
                                                      GFxState::State_FSCommandHandler,
                                                      GFxState::State_ExternalInterface,
                                                      GFxState::State_ActionControl,
                                                      GFxState::State_Log,
                                                      GFxState::State_FontLib,
                                                      GFxState::State_FontMap,
                                                      GFxState::State_FontProvider,
                                                      GFxState::State_Translator};

    pSharedState->GetStatesAddRef(pstates, stateQuery, 9);
    pUserEventHandler = *(GFxUserEventHandler *)pstates[0];
    pFSCommandHandler = *(GFxFSCommandHandler *)pstates[1];
    pExtIntfHandler = *(GFxExternalInterface *)pstates[2];
    pac = *(GFxActionControl *)pstates[3];
    pCachedLog = *(GFxLog *)pstates[4];

    UByte fontChanges;
    {
        GPtr<GFxFontLib> pfontLib = *(GFxFontLib *)pstates[5];
        GPtr<GFxFontMap> pfontMap = *(GFxFontMap *)pstates[6];
        GPtr<GFxFontProvider> pfontProvider = *(GFxFontProvider *)pstates[7];
        GPtr<GFxTranslator> ptranslator = *(GFxTranslator *)pstates[8];
        fontChanges =
            GFxFontManager::UpdateFontStates(pFontManagerStates, pfontLib, pfontMap, pfontProvider, ptranslator);
    }

    CachedLogFlag = 1;

    if (pac)
    {
        VerboseAction = (pac->GetActionFlags() & GFxActionControl::Action_Verbose) != 0;
        SuppressActionErrors = (pac->GetActionFlags() & GFxActionControl::Action_ErrorSuppress) != 0;
        LogRootFilenames = (pac->GetActionFlags() & GFxActionControl::Action_LogRootFilenames) != 0;
        LogLongFilenames = (pac->GetActionFlags() & GFxActionControl::Action_LongFilenames) != 0;
        LogChildFilenames = (pac->GetActionFlags() & GFxActionControl::Action_LogChildFilenames) != 0;
    }
    else
    {
        VerboseAction = 0;
        SuppressActionErrors = 0;
        LogRootFilenames = 0;
        LogLongFilenames = 0;
        LogChildFilenames = 0;
    }

    GFxMovieDefRootNode *pdefNode = RootMovieDefNodes.GetFirst();
    while (!RootMovieDefNodes.IsNull(pdefNode))
    {
        if (!pdefNode->ImportFlag)
        {
            pdefNode->BytesLoaded = pdefNode->pDefImpl->GetBytesLoaded();
            pdefNode->LoadingFrame = pdefNode->pDefImpl->GetLoadingFrame();
        }
        if (fontChanges)
            pdefNode->pFontManager->CleanCache();
        pdefNode = pdefNode->pNext;
    }

    if (fontChanges)
    {
        for (UInt movieIndex = 0; movieIndex < (UInt)MovieLevels.size(); movieIndex++)
            MovieLevels[movieIndex].pSprite->SetStateChangeFlags(fontChanges);
    }

    if (pLevel0Movie->GetLoadingFrame() == 0)
    {
        CachedLogFlag = 0;
        return 0;
    }

    if (LevelClipsChanged && pLevel0Movie->GetLoadingFrame() > 0)
    {
        LevelClipsChanged = false;
        for (UInt movieIndex = (UInt)MovieLevels.size(); movieIndex > 0; movieIndex--)
            MovieLevels[movieIndex - 1].pSprite->ExecuteFrame0Events();

        DoActions();
        ProcessLoadQueue();
    }

    TimeElapsed += deltaT;
    TimeRemainder += deltaT;

    Float minDelta = FrameTime;

    if (IntervalTimers.size() > 0)
    {
        UPInt i, n;
        UInt needCompress = 0;
        for (i = 0, n = IntervalTimers.size(); i < n; ++i)
        {
            if (IntervalTimers[i] && IntervalTimers[i]->IsActive())
            {
                IntervalTimers[i]->Invoke(this, FrameTime);

                Float delta = IntervalTimers[i]->GetNextInvokeTime() - TimeElapsed;
                if (delta < minDelta)
                    minDelta = delta;
            }
            else
                ++needCompress;
        }
        if (needCompress)
        {
            n = IntervalTimers.size();
            UInt j;
            for (i = j = 0; i < n; ++i)
            {
                if (!IntervalTimers[j] || !IntervalTimers[j]->IsActive())
                {
                    delete IntervalTimers[j];
                    IntervalTimers.remove(j);
                }
                else
                    ++j;
            }
        }
    }

    if (pLevel0Movie)
    {
        ProcessFocusKeyInfo focusKeyInfo;
        GPtr<GFxASCharacter> curFocused = LastFocused;
        GASEnvironment *penv = pLevel0Movie->GetASEnvironment();
        GASStringContext *stringContext = penv->GetSC();
        UInt updatedMask = 0;
        UInt allMask = (1u << MouseCursorCount) - 1;

        while (!unkF8.IsEmpty())
        {
            const GFxInputEventsQueue::Entry *pev = unkF8.Pop();
            if (pev->Type == GFxInputEventsQueue::Entry::KeyEvent)
            {
                int keyMask = 0;
                if (pev->Key.KeyCode != 0)
                {
                    GFxEventId::IdCode eventIdCode;
                    GFxEvent::EventType event;
                    if (pev->Key.Down)
                    {
                        eventIdCode = GFxEventId::Event_KeyDown;
                        event = GFxEvent::KeyDown;
                    }
                    else
                    {
                        eventIdCode = GFxEventId::Event_KeyUp;
                        event = GFxEvent::KeyUp;
                    }
                    GFxEventId eventId((UByte)eventIdCode, pev->Key.KeyCode, pev->Key.AsciiCode, pev->Key.CharCode);
                    eventId.SpecialKeysState = GFxSpecialKeysState(pev->Key.Flags);

                    for (UInt movieIndex = (UInt)MovieLevels.size(); movieIndex > 0; movieIndex--)
                        MovieLevels[movieIndex - 1].pSprite->PropagateKeyEvent(eventId, &keyMask);

                    pKeyboardState->NotifyListeners(stringContext, pev->Key.KeyCode, pev->Key.AsciiCode,
                                                    pev->Key.CharCode, event);

                    if (!DisableFocusKeys.IsTrue())
                        ProcessFocusKey(pev->Key.KeyCode, event, eventId.SpecialKeysState, &focusKeyInfo);
                }
                else if (pev->Key.CharCode != 0)
                {
                    if (curFocused)
                        curFocused->OnCharEvent(pev->Key.CharCode);
                }
            }
            else if (pev->Type == GFxInputEventsQueue::Entry::MouseEvent)
            {
                UInt mouseIndex = pev->Mouse.Index;
                updatedMask |= 1u << mouseIndex;
                MouseState[mouseIndex].UpdateState(pev);

                GPointF mousePos(pev->Mouse.X, pev->Mouse.Y);
                GPtr<GFxASCharacter> ptopMouseCharacter = GetTopMostEntity(mousePos, false, 0);
                MouseState[mouseIndex].SetActiveEntity(ptopMouseCharacter);
                UInt buttonsState = MouseState[mouseIndex].CurButtonsState;

                if (pev->Mouse.Buttons != 0)
                {
                    GPtr<GFxIMEManager> pIMEManager = GetIMEManager();
                    if (pIMEManager)
                    {
                        if (pIMEManager->IsMovieActive(this))
                        {
                            if (pev->Mouse.IsButtonDown())
                                pIMEManager->OnMouseDown(this, buttonsState, ptopMouseCharacter);
                            else
                                pIMEManager->OnMouseUp(this, buttonsState, ptopMouseCharacter);
                        }
                    }
                }

                GFxEventId::IdCode buttonEvent = GFxEventId::Event_Invalid;
                if (pev->Mouse.Buttons != 0 && (static_cast<UInt8>(pev->Mouse.Buttons) & 1))
                    buttonEvent = pev->Mouse.IsButtonDown() ? GFxEventId::Event_MouseDown : GFxEventId::Event_MouseUp;

                for (UInt movieIndex = (UInt)MovieLevels.size(); movieIndex > 0; movieIndex--)
                {
                    GFxSprite *pmovie = MovieLevels[movieIndex - 1].pSprite;
                    if (buttonEvent != 0)
                        pmovie->PropagateMouseEvent(GFxEventId(buttonEvent, 0, 0, 0, (UInt8)mouseIndex));
                    if (MouseState[mouseIndex].unk2C_3)
                        pmovie->PropagateMouseEvent(
                            GFxEventId(GFxEventId::Event_MouseMove, 0, 0, 0, (UInt8)mouseIndex));
                }

                if (MouseState[mouseIndex].unk2C_3 && !DisableFocusAutoRelease.IsTrue())
                    HideFocusRect();

                if (pev->Mouse.Flags & GFxInputEventsQueue::Entry::MouseWheel)
                {
                    if (ptopMouseCharacter)
                        ptopMouseCharacter->OnMouseWheelEvent(pev->Mouse.Wheel);
                }

                if (pASMouseListener && !pASMouseListener->IsEmpty() &&
                    (MouseState[mouseIndex].unk2C_3 || pev->Mouse.Buttons != 0 ||
                     (pev->Mouse.Flags & GFxInputEventsQueue::Entry::MouseWheel)))
                {
                    bool extensions = penv->CheckExtensions();
                    if (MouseState[mouseIndex].unk2C_3)
                        pASMouseListener->OnMouseMove(penv, mouseIndex);
                    if ((pev->Mouse.Flags & GFxInputEventsQueue::Entry::MouseWheel) || pev->Mouse.Buttons != 0)
                    {
                        GPointF pos(pev->Mouse.X, pev->Mouse.Y);
                        GPtr<GFxASCharacter> ptop = GetTopMostEntity(pos, true, 0);
                        if (pev->Mouse.Flags & GFxInputEventsQueue::Entry::MouseWheel)
                            pASMouseListener->OnMouseWheel(penv, mouseIndex, pev->Mouse.Wheel, ptop);
                        if (pev->Mouse.Buttons != 0)
                        {
                            for (UInt mask = 1, buttonId = 1; (mask & 0xFFFF) != 0; mask <<= 1, ++buttonId)
                            {
                                if (pev->Mouse.Buttons & mask)
                                {
                                    if (pev->Mouse.IsButtonDown())
                                        pASMouseListener->OnMouseDown(penv, mouseIndex, buttonId, ptop);
                                    else
                                        pASMouseListener->OnMouseUp(penv, mouseIndex, buttonId, ptop);
                                }
                                if (!extensions)
                                    break;
                            }
                        }
                    }
                }

                CheckMouseCursorType(mouseIndex, ptopMouseCharacter);

                if (pev->Mouse.IsButtonDown() && (static_cast<UInt8>(pev->Mouse.Buttons) & 1))
                {
                    GPtr<GFxASCharacter> curFocusedNow = LastFocused;
                    if (ptopMouseCharacter != curFocusedNow)
                    {
                        if (curFocusedNow && curFocusedNow->DoesAcceptMouseFocus())
                        {
                            if (!ptopMouseCharacter || !ptopMouseCharacter->DoesAcceptMouseFocus())
                                QueueSetFocusTo(NULL, ptopMouseCharacter, GFx_FocusMovedByMouse);
                            else
                                QueueSetFocusTo(ptopMouseCharacter, ptopMouseCharacter, GFx_FocusMovedByMouse);
                        }
                        else if (ptopMouseCharacter && ptopMouseCharacter->DoesAcceptMouseFocus())
                            QueueSetFocusTo(ptopMouseCharacter, ptopMouseCharacter, GFx_FocusMovedByMouse);
                    }
                }

                GFx_GenerateMouseEvents(mouseIndex, &MouseState[mouseIndex]);
            }
        }

        if (MouseSupportEnabled && (allMask & updatedMask) != allMask)
        {
            UInt mask = 1;
            for (UInt i = 0; i < MouseCursorCount; i++, mask <<= 1)
            {
                if (!(updatedMask & mask) && MouseState[i].unk2C_4)
                {
                    MouseState[i].RememberButtons();
                    GPointF pos = MouseState[i].LastPosition;
                    GPtr<GFxASCharacter> ptop = GetTopMostEntity(pos, false, 0);
                    MouseState[i].SetActiveEntity(ptop);
                    CheckMouseCursorType(i, ptop);
                    GFx_GenerateMouseEvents(i, &MouseState[i]);
                }
            }
        }

        FinalizeProcessFocusKey(&focusKeyInfo);
        MouseSupportEnabled = false;
    }

    if (TimeRemainder >= FrameTime)
    {
        DoActions();

        bool frameCatchUp = (frameCatchUpCount > 0);
        do
        {
            if (frameCatchUp)
                TimeRemainder -= FrameTime;
            else
                TimeRemainder = (Float)fmod(TimeRemainder, FrameTime);

            Float framePos = (TimeRemainder >= FrameTime) ? 0.0f : (TimeRemainder / FrameTime);

            for (UInt movieIndex = (UInt)MovieLevels.size(); movieIndex > 0; movieIndex--)
            {
                GFxSprite *pmovie = MovieLevels[movieIndex - 1].pSprite;
                pmovie->AdvanceFrame(1, framePos);
            }

            DoActions();
            ProcessLoadQueue();

        } while (frameCatchUpCount-- > 0 && TimeRemainder >= FrameTime);

        MouseSupportEnabled = true;
    }
    else
    {
        Float framePos = TimeRemainder / FrameTime;

        for (UInt movieIndex = (UInt)MovieLevels.size(); movieIndex > 0; movieIndex--)
        {
            GFxSprite *pmovie = MovieLevels[movieIndex - 1].pSprite;
            pmovie->AdvanceFrame(0, framePos);
        }

        TimeRemainder = (Float)fmod(TimeRemainder, FrameTime);

        DoActions();
        ProcessLoadQueue();
    }

    if (unkAB5)
    {
        unkAB8.resize(0);
        unkAB5 = false;
    }

    CachedLogFlag = 0;

    return GTL::gmin(minDelta, FrameTime - TimeRemainder);
}

// FUNCTION: 0x0095A3B0
bool GFxMovieRoot::SetVariable(const char *name, const GFxValue &input, SetVarType mode)
{
    if (!pLevel0Movie)
        return false;

    if (!name)
    {
        if (GetLog())
            GetLog()->LogError("Error: NULL pathToVar passed to SetVariable/SetDouble()\n");
        return false;
    }

    GFxDoublePrecisionGuard precision;
    GASEnvironment *env = pLevel0Movie->GetASEnvironment();
    GASString path = env->CreateString(name);
    GASValue value;
    GFxValue2ASValue(input, &value);

    bool result = pLevel0Movie->GetASEnvironment()->SetVariable(path, value, 0, mode == SV_Normal);
    if ((!result && mode != SV_Normal) || mode == SV_Permanent)
        AddStickyVariable(path, value, mode);
    return result;
}

// FUNCTION: 0x0095A510
bool GFxMovieRoot::SetVariableArray(SetArrayType type, const char *name, UInt index, const void *data, UInt count,
                                    SetVarType mode)
{
    if (!pLevel0Movie)
        return false;

    GFxDoublePrecisionGuard precision;
    GASEnvironment *env = pLevel0Movie->GetASEnvironment();
    GASString path = env->CreateString(name);
    GPtr<GASArrayObject> array;
    GASValue existing;
    GASObject *object;
    if (env->GetVariable(path, &existing) && existing.IsObject() && (object = existing.ToObject(env)) &&
        object->GetObjectType() == GASObjectInterface::Object_Array)
    {
        array = static_cast<GASArrayObject *>(object);
    }
    else
    {
        array = *new GASArrayObject(pLevel0Movie->GetASEnvironment());
    }
    if (index + count > (UInt)array->GetSize())
        array->Resize(index + count);

    switch (type)
    {
    case SA_Int:
        for (UInt i = 0; i < count; ++i)
            array->SetElement(index + i, GASValue(static_cast<const int *>(data)[i]));
        break;
    case SA_Float:
        for (UInt i = 0; i < count; ++i)
            array->SetElement(index + i, GASValue(static_cast<const Float *>(data)[i]));
        break;
    case SA_Double:
        for (UInt i = 0; i < count; ++i)
            array->SetElement(index + i, GASValue(static_cast<const Double *>(data)[i]));
        break;
    case SA_Value:
        for (UInt i = 0; i < count; ++i)
        {
            GASValue value;
            GFxValue2ASValue(static_cast<const GFxValue *>(data)[i], &value);
            array->SetElement(index + i, value);
        }
        break;
    case SA_String:
        for (UInt i = 0; i < count; ++i)
            array->SetElement(index + i,
                              GASValue(pGlobalContext->CreateString(static_cast<const char *const *>(data)[i])));
        break;
    case SA_StringW:
        for (UInt i = 0; i < count; ++i)
            array->SetElement(index + i,
                              GASValue(pGlobalContext->CreateString(static_cast<const wchar_t *const *>(data)[i])));
        break;
    }

    GASValue value;
    value.SetAsObject(array);
    bool result = pLevel0Movie->GetASEnvironment()->SetVariable(path, value, 0, mode == SV_Normal);
    if ((!result && mode != SV_Normal) || mode == SV_Permanent)
        AddStickyVariable(path, value, mode);
    return result;
}

// FUNCTION: 0x0095A990
bool GFxMovieRoot::SetVariableArraySize(const char *name, UInt size, SetVarType mode)
{
    if (!pLevel0Movie)
        return false;

    GASEnvironment *env = pLevel0Movie->GetASEnvironment();
    GASString path = env->CreateString(name);
    GPtr<GASArrayObject> array;
    GASValue existing;
    if (env->GetVariable(path, &existing) && existing.IsObject())
    {
        GASObject *object = existing.ToObject(env);
        if (object && object->GetObjectType() == GASObjectInterface::Object_Array)
        {
            array = static_cast<GASArrayObject *>(object);
            if (size != (UInt)array->GetSize())
                array->Resize(size);
            return true;
        }
    }

    array = *new GASArrayObject(pLevel0Movie->GetASEnvironment());
    array->Resize(size);
    GASValue value;
    value.SetAsObject(array);
    bool result = pLevel0Movie->GetASEnvironment()->SetVariable(path, value, 0, mode == SV_Normal);
    if ((!result && mode != SV_Normal) || mode == SV_Permanent)
        AddStickyVariable(path, value, mode);
    return result;
}

// FUNCTION: 0x0095AB60
GFxMovieRoot::GFxMovieRoot()
    : ViewportSet(false), PixelScale(1.0f), unkE0(0), BackgroundColor(0, 0, 0, 255), MouseCursorCount(1), UserData(0),
      MouseSupportEnabled(true), OnEventXmlsocketOndataCalled(false), OnEventXmlsocketOnxmlCalled(false),
      OnEventLoadProgressCalled(false), BackgroundSetByTag(false), MovieIsFocused(true)
{
    TimeElapsed = 0;
    TimeRemainder = 0;
    pLoadQueueHead = 0;
    pLoadQueueMTHead = 0;
    FrameTime = 1.0f / 12.0f;

    pSharedState = *new GFxSharedStateImpl(0);
    pASMouseListener = 0;
    pKeyboardState = *new GFxKeyboardState;
    pGlobalContext = *new GASGlobalContext(this);
    pRetValHolder = new ReturnValueHolder(pGlobalContext);
    pFontManagerStates = *new GFxFontManagerStates(pSharedState);

    ViewScaleX = 1.0f;
    ViewScaleY = 1.0f;
    InstanceNameCount = 0;
    VerboseAction = false;
    LogRootFilenames = false;
    LogLongFilenames = false;
    LogChildFilenames = false;
    ViewOffsetY = 0;
    ViewOffsetX = 0;
    LevelClipsChanged = true;
    pLevel0Movie = 0;
    SuppressActionErrors = false;
    AdvanceCalled = false;
    CachedLogFlag = false;
    ViewportSet = false;
    ViewScaleMode = SM_ShowAll;
    ViewAlignment = Align_Center;
    IsShowingRect = false;
    unkAB5 = false;
    unkAD0 = 0;
    LastIntervalTimerId = 0;
    pIMECandidateListStyle = 0;
    DirtyFlag = false;
    NoInvisibleAdvanceFlag = false;
    MouseCursorTypeOverridden = false;
    unkA98 = GTimer::GetTicks() / 1000;
    SafeRect.Clear();
    pInvokeAliases = 0;
}

// FUNCTION: 0x0095AFC0 GFxMovieRoot::SetMouseCursorCount

typedef GTL::ghash_node<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor> GFxEventHandlerNode;

// FUNCTION: 0x0095AFE0 GFxMovieRoot::GetMouseCursorCount

// FUNCTION: 0x0095AFF0 GFxASCharacter::GetTabIndex

// FUNCTION: 0x0095B000 GFxMovieRoot::SetVerboseAction

// FUNCTION: 0x0095B010 GFxMovieRoot::SetActionErrorsSuppress

// FUNCTION: 0x0095B020 GFxMovieRoot::SetBackgroundColor

// FUNCTION: 0x0095B030 GFxMovieRoot::GetBackgroundAlpha

// FUNCTION: 0x0095B050
void *GFxMovieRoot::GetUserData() const
{
    return UserData;
}

// FUNCTION: 0x0095B060 GFxMovieRoot::SetUserData

// FUNCTION: 0x0095B070 GFxMovieRoot::IsMovieFocused

// FUNCTION: 0x0095B080 GFxMovieRoot::SetNoInvisibleAdvanceFlag

// FUNCTION: 0x0095B090 GFxMovieRoot::ClearNoInvisibleAdvanceFlag

// FUNCTION: 0x0095B0A0 GFxMovieRoot::IsNoInvisibleAdvanceFlagSet

// FUNCTION: 0x0095B0C0 GFxMovieRoot::GetSharedImpl

// FUNCTION: 0x0095B0E0 GFxMovieRoot::GetVisibleFrameRect

// FUNCTION: 0x0095B140 GFxMovieRoot::GetSafeRect

// FUNCTION: 0x0095B170 GFxMovieRoot::SetSafeRect

// FUNCTION: 0x0095B1C0
void GFxMovieRoot::SetBackgroundAlpha(Float alpha)
{
    UByte value = (UByte)(int)(alpha * 255.0);
    if (value >= 255)
        value = (UByte)(value | 0xff);
    BackgroundColor.SetAlpha(value);
}

typedef GTL::ghash_node<GASString, GFxMovieRoot::InvokeAliasInfo, GASStringHashFunctor> InvokeAliasNode;

template GFxMovieRoot::InvokeAliasInfo *GTL::ghash<
    GASString, GFxMovieRoot::InvokeAliasInfo, GASStringHashFunctor, InvokeAliasNode,
    GTL::ghashset_entry<InvokeAliasNode, InvokeAliasNode::node_hashf> >::get(const GASString &);

// Restarts the movie: releases every level, reloads the level-0 definition into a new root sprite and replays
// the mouse cursor state to the user event handler.
// FUNCTION: 0x0095B200
void GFxMovieRoot::Restart()
{
    if (!pLevel0Movie)
        return;

    bool imeWasActive = false;
    GPtr<GFxIMEManager> pimeManager = GetIMEManager();
    if (pimeManager && pimeManager->IsMovieActive(this))
    {
        imeWasActive = true;
        pimeManager->SetActiveMovie(0);
    }

    delete pIMECandidateListStyle;
    pIMECandidateListStyle = 0;

    GPtr<GFxMovieDefImpl> pdef = pLevel0Movie->GetResourceMovieDef();

    ReleaseLevelMovie(0);
    pGlobalContext->UnregisterAllClasses();
    ModalClip = 0;
    if (unkAB5)
    {
        unkAB8.resize(0);
        unkAB5 = false;
    }
    unkAD0 = 0;
    DisableFocusKeys = Bool3W();
    DisableFocusRolloverEvent = Bool3W();
    AlwaysEnableFocusArrowKeys = Bool3W();
    DisableFocusAutoRelease = Bool3W();

    GPtr<GFxSprite> pmovie = *new GFxSprite(pdef->GetDataDef(), pdef, this, 0, GFxResourceId(0x40000), false);
    if (!pmovie)
        return;

    if (pUserEventHandler)
    {
        for (UInt i = 0; i < MouseCursorCount; i++)
        {
            GFxMouseCursorEvent showEvent;
            showEvent.Type = GFxEvent::DoShowMouse;
            showEvent.CursorShape = GFxMouseCursorEvent::ARROW;
            showEvent.MouseIndex = i;
            pUserEventHandler->HandleEvent(this, showEvent);
            GFxMouseCursorEvent cursorEvent(GFxMouseCursorEvent::ARROW, i);
            pUserEventHandler->HandleEvent(this, cursorEvent);
        }
    }

    pKeyboardState->ResetState();

    delete pInvokeAliases;
    pInvokeAliases = 0;

    pmovie->SetLevel(0);
    SetLevelMovie(0, pmovie);
    ResolveStickyVariables(pmovie);

    if (imeWasActive)
        pimeManager->SetActiveMovie(this);

    Advance(0.0f, 0);
    DirtyFlag = true;
}

// From src/ThirdParty_Scaleform/0x0095B470_FUN_0095B470.cpp
// FUNCTION: 0x0095B470
GFxMovieRoot::~GFxMovieRoot()
{
    GPtr<GFxIMEManager> pimeManager = GetIMEManager();
    if (pimeManager && pimeManager->IsMovieActive(this))
        pimeManager->ClearActiveMovie();

    delete pIMECandidateListStyle;

    pFontManagerStates = 0;

    if (pLevel0Movie)
    {
        pGlobalContext->GetStringManager()->SetLeakReportLog(pLevel0Movie->GetLog(), pLevel0Def->GetFileURL());
    }

    ShutdownTimers();

    for (UPInt i = MovieLevels.size(); i > 0; --i)
        MovieLevels[i - 1].pSprite->ClearDisplayList();

    for (UPInt i = MovieLevels.size(); i > 0; --i)
        MovieLevels[i - 1].pSprite->ForceShutdown();

    MovieLevels.clear();

    ClearStickyVariables();

    delete pRetValHolder;

    while (pLoadQueueHead)
    {
        GFxLoadQueueEntry *pentry = pLoadQueueHead;
        pLoadQueueHead = pentry->pNext;
        delete pentry;
    }

    while (pLoadQueueMTHead)
    {
        GFxLoadQueueEntryMT *pentry = pLoadQueueMTHead;
        pLoadQueueMTHead = pentry->pNext;
        delete pentry;
    }

    *(GFxMovieRoot **)((UByte *)pGlobalContext.GetPtr() + 0x27C) = 0;

    delete pInvokeAliases;
}

// Registers the object or character and the function Invoke calls for an alias name.
// FUNCTION: 0x0095B880
void GFxMovieRoot::AddInvokeAlias(const GASString &alias, GFxCharacterHandle *pthisChar, GASObject *pthisObj,
                                  const GASFunctionRef &func)
{
    if (!pInvokeAliases)
        pInvokeAliases = new GASStringHash<InvokeAliasInfo>;
    InvokeAliasInfo info;
    info.ThisObject = pthisObj;
    info.ThisChar = pthisChar;
    info.Function = func;
    pInvokeAliases->add(alias, info);
}

// FUNCTION: 0x0095B9C0
GFxCharacter *GFxShapeCharacterDef::CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id, GFxMovieDefImpl *)
{
    return new GFxGenericCharacter(this, parent, id);
}

// Shared ICF stub (0x0095B9C0).
GFxCharacter *GFxCharacterDef::CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id, GFxMovieDefImpl *)
{
    return new GFxGenericCharacter(this, parent, id);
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
