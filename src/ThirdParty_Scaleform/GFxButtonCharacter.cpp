// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxButtonCharacter.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxButton.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GTLTypes.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxLog.h"
#include "gfx/GASButtonCtorFunction.h"

// === FROM GFxButtonCharacter.cpp ===

// Returns pASButtonObj at +0xB8 (GFxButtonCharacter vftable slot 53,
// GetASObject). Returns pDef at +0x98
// (GFxButtonCharacter/GFxEditTextCharacter/GFxSprite vftable slot 17).
// FUNCTION: 0x0042F980
GFxCharacterDef *GFxButtonCharacter::GetCharacterDef() const
{
    return pDef;
}

// FUNCTION: 0x0042F9C0
GASObject *GFxButtonCharacter::GetASObject()
{
    return pASButtonObj;
}

GASObject *GFxButtonCharacter::GetASObject() const
{
    return pASButtonObj;
}

// FUNCTION: 0x0096EB80 GFxCharacter::SetMatrix

// FUNCTION: 0x0096EBB0 GFxCharacter::SetCxform

// FUNCTION: 0x0096EBD0 GFxASCharacter::SetTrackAsMenuFlag

// FUNCTION: 0x0096EBF0
void GFxButtonCharacter::SetScale9Grid(const GFxScale9Grid *grid)
{
    GFxScale9Grid *old = pScale9Grid;
    const bool changed = (grid != 0) != (old != 0);
    if (!grid)
    {
        GFxScale9Grid::operator delete(old);
        SetScale9GridExists(false);
        pScale9Grid = 0;
    }
    else
    {
        if (!old)
            pScale9Grid = new GFxScale9Grid;
        *pScale9Grid = *grid;
        SetScale9GridExists(true);
    }
    GetMovieRoot()->SetDirtyFlag();
    if (changed)
        PropagateScale9GridExists();
}

// FUNCTION: 0x0096EC80
bool GFxButtonRecord::Read(GFxLoadProcess *load, GFxTagType tagType)
{
    const UInt flags = load->ReadU8();
    if (!flags)
        return false;

    GFxStream *stream = load->GetStream();
    Flags = 0;
    if (flags & 8)
        Flags = Flag_HitTest;
    if (flags & 4)
        Flags |= Flag_Down;
    if (flags & 2)
        Flags |= Flag_Over;
    if (flags & 1)
        Flags |= Flag_Up;

    CharacterId = GFxResourceId(load->ReadU16());
    ButtonLayer = load->ReadU16();
    stream->ReadMatrix(&ButtonMatrix);
    if (tagType == GFxTag_ButtonCharacter2)
        stream->ReadCxformRgba(&ButtonCxform);
    if (flags & 0x10)
        GFx_LoadFilters(stream, 0);
    if (flags & 0x20)
    {
        UByte blend = stream->ReadU8();
        if (blend < 1 || blend > 14)
            blend = 1;
        BlendMode = GRenderer::BlendType(blend);
    }
    else
    {
        BlendMode = GRenderer::BlendType(0);
    }
    return true;
}

// FUNCTION: 0x0096EE80 std::garray_base<GFxButtonRecord>::reserve

// FUNCTION: 0x0096EF20
inline __declspec(noinline) GPtr<GFxASCharacter> GFxMouseState::GetActiveEntity()
{
    return ActiveEntity;
}

// FUNCTION: 0x0096EF90
void GFx_GenerateMouseEvents(UInt mouseIndexArg, GFxMouseState *msArg)
{
    GPtr<GFxASCharacter> activeEntityVar = msArg->GetActiveEntity();
    GPtr<GFxASCharacter> topmostEntityVar = msArg->GetTopmostEntity();

    if (msArg->PrevButtonsState & 1)
    {
        if (!msArg->MouseInsideEntityLast)
        {
            if (topmostEntityVar == activeEntityVar)
            {
                if (activeEntityVar)
                {
                    activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_DragOver, GFxKey::VoidSymbol, 0, 0,
                                                              (UInt8)mouseIndexArg,
                                                              activeEntityVar->IncrementRollOverCnt()));
                }
                msArg->MouseInsideEntityLast = true;
            }
        }
        else if (topmostEntityVar != activeEntityVar)
        {
            if (activeEntityVar)
            {
                activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_DragOut, GFxKey::VoidSymbol, 0, 0,
                                                          (UInt8)mouseIndexArg,
                                                          activeEntityVar->DecrementRollOverCnt()));
            }
            msArg->MouseInsideEntityLast = false;
        }

        if ((!activeEntityVar || activeEntityVar->GetTrackAsMenu()) && topmostEntityVar &&
            topmostEntityVar != activeEntityVar && topmostEntityVar->GetTrackAsMenu())
        {
            activeEntityVar = topmostEntityVar;
            activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_DragOver, GFxKey::VoidSymbol, 0, 0,
                                                      (UInt8)mouseIndexArg, activeEntityVar->IncrementRollOverCnt()));
            msArg->MouseInsideEntityLast = true;
        }

        if (!(msArg->CurButtonsState & 1) && activeEntityVar)
        {
            if (msArg->MouseInsideEntityLast)
            {
                activeEntityVar->OnButtonEvent(
                    GFxEventId(GFxEventId::Event_Release, GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg));
            }
            else
            {
                if (!activeEntityVar->GetTrackAsMenu())
                {
                    activeEntityVar->OnButtonEvent(
                        GFxEventId(GFxEventId::Event_ReleaseOutside, GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg));
                }
                activeEntityVar = NULL;
            }
        }
    }

    if (!(msArg->PrevButtonsState & 1))
    {
        if (topmostEntityVar != activeEntityVar)
        {
            if (activeEntityVar)
            {
                activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_RollOut, GFxKey::VoidSymbol, 0, 0,
                                                          (UInt8)mouseIndexArg,
                                                          activeEntityVar->DecrementRollOverCnt()));
            }
            activeEntityVar = topmostEntityVar;
            if (activeEntityVar)
            {
                activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_RollOver, GFxKey::VoidSymbol, 0, 0,
                                                          (UInt8)mouseIndexArg,
                                                          activeEntityVar->IncrementRollOverCnt()));
            }
            msArg->MouseInsideEntityLast = true;
        }

        if (msArg->CurButtonsState & 1)
        {
            if (activeEntityVar)
            {
                activeEntityVar->OnButtonEvent(
                    GFxEventId(GFxEventId::Event_Press, GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg));
            }
            msArg->MouseInsideEntityLast = true;
        }
    }

    msArg->ActiveEntity = activeEntityVar.GetPtr();
}

// FUNCTION: 0x0096F3B0 std::garray<GFxButtonRecord>::resize_impl

// FUNCTION: 0x0096F470
void GFxButtonCharacterDef::GFxSoundInfo::Read(GFxStream *stream)
{
    LoopCount = 0;
    OutPoint = 0;
    InPoint = 0;
    stream->ReadUInt(2);
    StopPlayback = stream->ReadUInt(1) != 0;
    NoMultiple = stream->ReadUInt(1) != 0;
    HasEnvelope = stream->ReadUInt(1) != 0;
    HasLoops = stream->ReadUInt(1) != 0;
    HasOutPoint = stream->ReadUInt(1) != 0;
    HasInPoint = stream->ReadUInt(1) != 0;
    if (HasInPoint)
        InPoint = stream->ReadU32();
    if (HasOutPoint)
        OutPoint = stream->ReadU32();
    if (HasLoops)
        LoopCount = stream->ReadU16();
    if (HasEnvelope)
    {
        int count = stream->ReadU8();
        Envelopes.resize(count);
        for (int i = 0; i < count; ++i)
        {
            Envelopes[i].Mark44 = stream->ReadU32();
            Envelopes[i].Level0 = stream->ReadU16();
            Envelopes[i].Level1 = stream->ReadU16();
        }
    }
    else
    {
        Envelopes.resize(0);
    }
    stream->LogParse("  HasEnvelope = %d\n", HasEnvelope);
    stream->LogParse("  HasLoops = %d\n", HasLoops);
    stream->LogParse("  HasOutPoint = %d\n", HasOutPoint);
    stream->LogParse("  HasInPoint = %d\n", HasInPoint);
    stream->LogParse("  InPoint = %d\n", InPoint);
    stream->LogParse("  OutPoint = %d\n", OutPoint);
    stream->LogParse("  LoopCount = %d\n", LoopCount);
    stream->LogParse("  envelope size = %d\n", Envelopes.size());
}

// FUNCTION: 0x0096F7A0
GFxButtonAction::~GFxButtonAction()
{
    UInt count = Actions.size();
    for (UInt i = 0; i < count; ++i)
        Actions[i]->Release();
    Actions.resize(0);
}

// FUNCTION: 0x0096F860
void GFxButtonAction::Read(GFxStream *stream, GFxTagType tagType)
{
    if (tagType == GFxTag_ButtonCharacter)
        Conditions = OVER_DOWN_TO_OVER_UP;
    else
        Conditions = stream->ReadU16();
    stream->LogParseAction("-- actions in button\n");
    GASActionBufferData *action = new GASActionBufferData;
    action->Read(stream);
    GTL::garray<GASActionBufferData *> *actions = &Actions;
    UPInt count = actions->size() + 1;
    actions->resize(count);
    (*actions)[count - 1] = action;
}

// FUNCTION: 0x0096F930 std::garray<GFxButtonAction>::resize_impl

// FUNCTION: 0x0096FA10 GFxButtonCharacterDef::GFxButtonSoundDef::~GFxButtonSoundDef

// FUNCTION: 0x0096FA80 GFxButtonCharacterDef::GFxButtonSoundDef::GFxButtonSoundDef

// FUNCTION: 0x0096FAC0
void GFxButtonCharacterDef::Read(GFxLoadProcess *p, GFxTagType tagType)
{
    if (tagType == GFxTag_ButtonCharacter)
    {
        for (;;)
        {
            GFxButtonRecord r;
            if (r.Read(p, tagType) == false)
                break;
            UInt i = 0;
            while (i < ButtonRecords.size() && ButtonRecords[i].ButtonLayer <= r.ButtonLayer)
                i++;
            ButtonRecords.insert(i, r);
        }

        ButtonActions.resize(ButtonActions.size() + 1);
        ButtonActions.back().Read(p->GetStream(), tagType);
    }
    else if (tagType == GFxTag_ButtonSound)
    {
        Sound = new GFxButtonSoundDef;
        p->LogParse("button sound options:\n");
        for (int i = 0; i < 4; i++)
        {
            GFxButtonSoundInfo &bs = Sound->ButtonSounds[i];
            bs.SoundId = p->ReadU16();
            if (bs.SoundId > 0)
            {
                p->LogParse("\n    SoundId = %d\n", bs.SoundId);
                bs.SoundStyle.Read(p->GetStream());
            }
        }
    }
    else if (tagType == GFxTag_ButtonCharacter2)
    {
        UByte flags = p->ReadU8();
        Menu = (flags != 0);

        int actionOffset = p->ReadU16();
        int nextActionPos = p->Tell() + actionOffset - 2;

        for (;;)
        {
            GFxButtonRecord r;
            if (r.Read(p, tagType) == false)
                break;
            UInt i = 0;
            while (i < ButtonRecords.size() && ButtonRecords[i].ButtonLayer <= r.ButtonLayer)
                i++;
            ButtonRecords.insert(i, r);
        }

        if (actionOffset > 0)
        {
            p->SetPosition(nextActionPos);

            for (;;)
            {
                int nextActionOffset = p->ReadU16();
                nextActionPos = p->Tell() + nextActionOffset - 2;

                ButtonActions.resize(ButtonActions.size() + 1);
                ButtonActions.back().Read(p->GetStream(), tagType);

                if (nextActionOffset == 0 || p->Tell() >= p->GetTagEndPosition())
                    break;

                p->SetPosition(nextActionPos);
            }
        }
    }
}

// FUNCTION: 0x0096FF80 GASButtonObject::GetObjectType

// FUNCTION: 0x0096FF90
GASButtonObject::GASButtonObject(GASGlobalContext *gCtxtArg, GFxASCharacter *buttonArg)
    : GASObject(), pButton(buttonArg)
{
    GASEnvironment *penv = buttonArg->GetASEnvironment();
    Set__proto__(penv->GetSC(), gCtxtArg->GetPrototype(GASBuiltin_Button));
}

// FUNCTION: 0x00970020
GASButtonObject::GASButtonObject(GASEnvironment *penv) : GASObject()
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Button));
}

// FUNCTION: 0x00970090
GASObject *GASButtonCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASButtonObject(penv);
}

// FUNCTION: 0x009700C0
GFxButtonCharacter::GFxButtonCharacter(GFxButtonCharacterDef *def, GFxMovieDefImpl *pbindingDefImpl,
                                       GFxASCharacter *parent, GFxResourceId id)
    : GFxASCharacter(pbindingDefImpl, parent, id), pDef(def), pScale9Grid(0), LastMousePos(0),
      MouseState(GFxButtonRecord::Event_MouseUp)
{
    GASSERT(pDef);

    SetScale9Grid(def->GetScale9Grid());
    SetTrackAsMenuFlag(pDef->Menu);

    UPInt r, rcount = pDef->ButtonRecords.size();
    RecordCharacter.resize(rcount);

    for (r = 0; r < rcount; r++)
    {
        const GFxButtonRecord &rec = pDef->ButtonRecords[r];
        GFxCharacterCreateInfo ccinfo = pbindingDefImpl->GetCharacterCreateInfo(rec.CharacterId);
        if (ccinfo.pCharDef)
        {
            const Matrix &mat = pDef->ButtonRecords[r].ButtonMatrix;
            const Cxform &cx = pDef->ButtonRecords[r].ButtonCxform;
            GPtr<GFxCharacter> ch = *ccinfo.pCharDef->CreateCharacterInstance(this, id, ccinfo.pBindDefImpl);
            RecordCharacter[r] = ch;
            ch->SetMatrix(mat);
            ch->SetCxform(cx);
            ch->Restart();
            ch->SetBlendMode(rec.BlendMode);

            GFxCharacter *p = ch->GetParent();
            ch->SetScale9GridExists(false);
            while (p)
            {
                if (p->GetScale9Grid() != 0)
                {
                    ch->SetScale9GridExists(true);
                    ch->PropagateScale9GridExists();
                    break;
                }
                p = p->GetParent();
            }
        }
    }

    pASButtonObj = *new GASButtonObject(GetGC(), this);
    pProto = pASButtonObj->Get__proto__();
}

// Dispatches a rollover event when the movie root permits it.
// FUNCTION: 0x00970350
inline void GFxButtonCharacter::OnGettingKeyboardFocus()
{
    GFxMovieRoot *root = GetMovieRoot();
    if (root && !root->DisableFocusRolloverEvent.IsTrue())
        OnButtonEvent(GFxEventId::Event_RollOver);
}

// FUNCTION: 0x009703B0
inline bool GFxButtonCharacter::OnLosingKeyboardFocus(GFxASCharacter *, GFxFocusMovedType)
{
    GFxMovieRoot *root = GetMovieRoot();
    if (root->IsFocusRectShown() && !root->DisableFocusRolloverEvent.IsTrue())
        OnButtonEvent(GFxEventId::Event_RollOut);
    return true;
}

// Returns the standard member bitmask for GFxButtonCharacter (slot 59, +0xEC).
// FUNCTION: 0x00970410
inline UInt32 GFxButtonCharacter::GetStandardMemberBitMask() const
{
    return UInt32(M_BitMask_PhysicalMembers | M_BitMask_CommonMembers | (1 << M_target) | (1 << M_url) |
                  (1 << M_blendMode) | (1 << M_cacheAsBitmap) | (1 << M_filters) | (1 << M_focusrect) |
                  (1 << M_enabled) | (1 << M_trackAsMenu) | (1 << M_tabEnabled) | (1 << M_tabIndex) |
                  (1 << M_useHandCursor) | (1 << M_quality) | (1 << M_highquality) | (1 << M_soundbuftime) |
                  (1 << M_xmouse) | (1 << M_ymouse));
}

// The hand cursor while the button is enabled and its useHandCursor is true.
// FUNCTION: 0x00970420
inline UInt GFxButtonCharacter::GetCursorType() const
{
    const GASEnvironment *penv = GetASEnvironment();
    GASValue useHand;
    if (penv && GetEnabled() &&
        const_cast<GFxButtonCharacter *>(this)->GetMemberRaw(penv->GetSC(), penv->GetBuiltin(GASBuiltin_useHandCursor),
                                                             &useHand) &&
        useHand.ToBool(penv))
        return GFxMouseCursorEvent::HAND;
    return GFxMouseCursorEvent::ARROW;
}

// FUNCTION: 0x009704E0
inline void GFxButtonCharacter::PropagateScale9GridExists()
{
    bool hasGrid = GetScale9Grid() != 0;
    if (DoesScale9GridExist() || !hasGrid)
    {
        for (UInt i = 0; i < RecordCharacter.size(); ++i)
        {
            GFxCharacter *child = RecordCharacter[i];
            if (child)
            {
                child->SetScale9GridExists(DoesScale9GridExist() || hasGrid);
                child->PropagateScale9GridExists();
            }
        }
    }
}

// FUNCTION: 0x00970540
inline void GFxButtonCharacter::Restart()
{
    UPInt count = RecordCharacter.size();
    UPInt i = 0;
    LastMousePos.x = 0;
    LastMousePos.y = 0;
    MouseState = GFxButtonRecord::Event_MouseUp;
    RollOverCnt = 0;
    for (; i < count; ++i)
        RecordCharacter[i]->Restart();
    GetMovieRoot()->SetDirtyFlag();
}

// FUNCTION: 0x009705A0
inline void GFxButtonCharacter::AdvanceFrame(bool nextFrame, Float framePos)
{
    DoMouseDrag();
    for (UInt i = 0; i < pDef->ButtonRecords.size(); ++i)
    {
        GFxCharacter *child = RecordCharacter[i];
        const GFxButtonRecord &record = pDef->ButtonRecords[i];
        if (child && record.MatchMouseState(MouseState))
            child->AdvanceFrame(nextFrame, framePos);
    }
}

// Frees the chain of blocks linked through +0x9ec, starting at self[0], then
// resets the four words. (Owner class unknown: the function takes its object in
// ecx, so it is a __fastcall helper.)

// Inserts a hashed entry, moving the displaced entry and fixing its chain when
// the home slot is occupied.

// FUNCTION: 0x00970630
inline void GFxButtonCharacter::Display(GFxDisplayContext &context)
{
    UInt i = 0;
    if (pDef->ButtonRecords.size())
    {
        GFxResourceBinding *psave = context.pResourceBinding;
        context.pResourceBinding = &pDefImpl->GetResourceBinding();
        GRenderer *prenderer = context.GetRenderer();
        for (; i < pDef->ButtonRecords.size(); ++i)
        {
            const GFxButtonRecord &rec = pDef->ButtonRecords[i];
            GFxCharacter *ch = RecordCharacter[i];
            if (ch && rec.MatchMouseState(MouseState))
            {
                prenderer->PushBlendMode(ch->GetBlendMode());
                ch->Display(context);
                prenderer->PopBlendMode();
            }
        }
        context.pResourceBinding = psave;
        DoDisplayCallback();
    }
}

// === FROM GFxButtonCharacterDef.cpp ===

// FUNCTION: 0x00970730
inline GFxASCharacter *GFxButtonCharacter::GetTopMostMouseEntity(const GPointF &point, bool testAll,
                                                                 const GFxASCharacter *ignore)
{
    GUNUSED(testAll);
    if (GetVisible() && ignore != this)
    {
        Matrix m = GetMatrix();
        GPointF p;
        m.TransformByInverse(&p, point);
        for (UInt i = 0; i < pDef->ButtonRecords.size(); ++i)
        {
            GFxButtonRecord &rec = pDef->ButtonRecords[i];
            if (rec.CharacterId != GFxResourceId::InvalidId && (rec.Flags & GFxButtonRecord::Flag_HitTest))
            {
                GPointF subp;
                rec.ButtonMatrix.TransformByInverse(&subp, p);
                if (i < RecordCharacter.size())
                {
                    GFxCharacter *ch = RecordCharacter[i];
                    if (ch && ch->GetCharacterDef()->DefPointTestLocal(subp, true, this))
                        return this;
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x00970820
inline bool GFxButtonCharacter::IsTabable() const
{
    if (!GetVisible())
        return false;
    if (!IsTabEnabledFlagDefined())
    {
        GASObject *pproto = pProto;
        if (pproto)
        {
            GASValue val;
            const GASEnvironment *penv = GetASEnvironment();
            if (pproto->GetMemberRaw(penv->GetSC(), penv->CreateConstString("tabEnabled"), &val))
                return val.ToBool(penv);
        }
        return true;
    }
    return IsTabEnabledFlagTrue();
}

// FUNCTION: 0x00970900
inline void GFxButtonCharacter::SwitchState(GFxButtonRecord::MouseState prevState)
{
    for (UInt i = 0; i < pDef->ButtonRecords.size(); ++i)
    {
        const GFxButtonRecord &record = pDef->ButtonRecords[i];
        UByte flags;
        switch (MouseState)
        {
        case GFxButtonRecord::Event_MouseUp:
            goto up;
        case GFxButtonRecord::Event_MouseDown:
            goto down;
        case GFxButtonRecord::MOUSE_OVER:
            goto over;
        default:
            continue;
        }
    over:
        flags = record.Flags;
        if (!(flags & GFxButtonRecord::Flag_Over))
            continue;
        if (prevState == GFxButtonRecord::Event_MouseUp)
        {
            if (flags & GFxButtonRecord::Flag_Up)
                continue;
            goto restart;
        }
        if (prevState == GFxButtonRecord::Event_MouseDown)
        {
            if (flags & GFxButtonRecord::Flag_Down)
                continue;
            goto restart;
        }
        if (prevState != GFxButtonRecord::MOUSE_OVER)
            goto restart;
        continue;
    down:
        flags = record.Flags;
        if (!(flags & GFxButtonRecord::Flag_Down))
            continue;
        if (prevState == GFxButtonRecord::Event_MouseUp)
        {
            if (flags & GFxButtonRecord::Flag_Up)
                continue;
            goto restart;
        }
        if (prevState == GFxButtonRecord::Event_MouseDown)
            continue;
        if (prevState != GFxButtonRecord::MOUSE_OVER)
            goto restart;
        if (!(flags & GFxButtonRecord::Flag_Over))
            goto restart;
        continue;
    up:
        flags = record.Flags;
        if (!(flags & GFxButtonRecord::Flag_Up))
            continue;
        if (prevState == GFxButtonRecord::Event_MouseUp)
            continue;
        if (prevState == GFxButtonRecord::Event_MouseDown)
        {
            if (flags & GFxButtonRecord::Flag_Down)
                continue;
            goto restart;
        }
        if (prevState != GFxButtonRecord::MOUSE_OVER)
            goto restart;
        if (flags & GFxButtonRecord::Flag_Over)
            continue;
    restart:
        RecordCharacter[i]->Restart();
    }
}

// FUNCTION: 0x009709D0
inline bool GFxButtonCharacter::GetMember(GASEnvironment *penv, const GASString &name, GASValue *val)
{
    if (name.IsStandardMember() && GetStandardMember(GetStandardMemberConstant(name), val, false))
        return true;

    if (pASButtonObj)
        return static_cast<GASObjectInterface *>(pASButtonObj.GetPtr())->GetMember(penv, name, val);

    if (penv && name == penv->GetBuiltin(GASBuiltin__global))
    {
        val->SetAsObject(penv->GetGC()->pGlobal);
        return true;
    }
    return false;
}

// Handles the button properties: scale9Grid and hitTestDisable.
// FUNCTION: 0x00970A70
inline bool GFxButtonCharacter::SetStandardMember(StandardMember member, const GASValue &val, bool opcode)
{
    if (GFxASCharacter::SetStandardMember(member, val, opcode))
        return true;

    switch (member)
    {
    case M_scale9Grid:
        if (GetASEnvironment()->GetVersion() >= 8)
        {
            GASEnvironment *env = GetASEnvironment();
            GASObject *obj = val.ToObject(env);
            if (obj && obj->GetObjectType() == Object_Rectangle)
            {
                GASRectangleObject *rect = static_cast<GASRectangleObject *>(obj);
                GASRect r;
                rect->GetProperties(env, r);
                GFxScale9Grid grid;
                grid.x = PixelsToTwips(Float(r.Left));
                grid.y = PixelsToTwips(Float(r.Top));
                grid.w = PixelsToTwips(Float(r.Right - r.Left));
                grid.h = PixelsToTwips(Float(r.Bottom - r.Top));
                SetScale9Grid(&grid);
            }
            else
            {
                const bool changed = pScale9Grid != 0;
                GFxScale9Grid::operator delete(pScale9Grid);
                SetScale9GridExists(false);
                pScale9Grid = 0;
                GetMovieRoot()->SetDirtyFlag();
                if (changed)
                    PropagateScale9GridExists();
            }
            return true;
        }
        break;

    case M_hitTestDisable:
        if (GetASEnvironment()->CheckExtensions())
        {
            SetHitTestDisableFlag(val.ToBool(GetASEnvironment()));
            return true;
        }
        break;
    }
    return false;
}

// Stores the flag and passes it to every record character.
// FUNCTION: 0x00970C10
inline void GFxButtonCharacter::SetStateChangeFlags(UInt8 flags)
{
    UInt count = RecordCharacter.size();
    StateChangeFlags = flags;
    for (UInt i = 0; i < count; i++)
    {
        GFxCharacter *child = RecordCharacter[i];
        if (child)
            child->SetStateChangeFlags(flags);
    }
}

// FUNCTION: 0x00970C60
inline bool GFxButtonCharacter::PointTestLocal(const GPointF &pt, UInt8 hitTestMask) const
{
    if (IsHitTestDisableFlagSet())
        return false;
    if ((hitTestMask & HitTest_IgnoreInvisible) && !GetVisible())
        return false;
    if (!DoesScale9GridExist())
    {
        if (!GetBounds(Matrix()).Contains(pt))
            return false;
        if (!(hitTestMask & HitTest_TestShape))
            return true;
    }
    for (UPInt i = 0; i < pDef->ButtonRecords.size(); i++)
    {
        const GFxButtonRecord &rec = pDef->ButtonRecords[i];
        if (rec.CharacterId == GFxResourceId::InvalidId || !(rec.Flags & GFxButtonRecord::Flag_HitTest))
            continue;
        GFxCharacter *ch = RecordCharacter[i];
        if (ch && (!(hitTestMask & HitTest_IgnoreInvisible) || ch->GetVisible()))
        {
            Matrix m = ch->GetMatrix();
            GPointF a;
            m.TransformByInverse(&a, pt);
            if (ch->PointTestLocal(a, hitTestMask))
                return true;
        }
    }
    return false;
}

// The bounds of one record's character in the given space; empty when the
// record has no character.
// FUNCTION: 0x00970DE0
inline GRectF GFxButtonCharacter::vf73(const Matrix &transform, UInt recordIndex) const
{
    GRectF bounds(0);
    Matrix m;
    if (RecordCharacter[recordIndex])
    {
        m = transform;
        m.Prepend(RecordCharacter[recordIndex]->GetMatrix());
        bounds = RecordCharacter[recordIndex]->GetBounds(m);
    }
    return bounds;
}

// The rectangle bounds of one record's character in the given space; empty
// when the record has no character.
// FUNCTION: 0x00970E90
inline GRectF GFxButtonCharacter::GetRectBoundsOfRecord(const Matrix &transform, UInt recordIndex) const
{
    GRectF bounds(0);
    Matrix m;
    if (RecordCharacter[recordIndex])
    {
        m = transform;
        m.Prepend(RecordCharacter[recordIndex]->GetMatrix());
        bounds = RecordCharacter[recordIndex]->GetRectBounds(m);
    }
    return bounds;
}

// The focus rectangle: the bounds of the first non-empty state, from the
// hit-test shape down to up, else the whole button.
// FUNCTION: 0x00970F40
inline GRectF GFxButtonCharacter::GetFocusRect() const
{
    Matrix m;
    GRectF rect;
    rect = vf74(m, 3);
    if (!rect.IsNull())
        return rect;
    rect = vf74(m, 2);
    if (!rect.IsNull())
        return rect;
    rect = vf74(m, 1);
    if (!rect.IsNull())
        return rect;
    rect = vf74(m, 0);
    if (!rect.IsNull())
        return rect;
    return GetBounds(m);
}

// FUNCTION: 0x00971140
inline bool GFxButtonCharacter::GetStandardMember(StandardMember member, GASValue *val, bool opcode) const
{
    if (GFxASCharacter::GetStandardMember(member, val, opcode))
        return true;

    switch (member)
    {
    case M_hitTestDisable:
        if (GetASEnvironment()->CheckExtensions())
        {
            val->SetBool(IsHitTestDisableFlagSet());
            return true;
        }
        break;

    case M_scale9Grid:
        if (GetASEnvironment()->GetVersion() >= 8)
        {
            if (pScale9Grid)
            {
                GASEnvironment *env = const_cast<GASEnvironment *>(GetASEnvironment());
                GPtr<GASRectangleObject> rect = *new GASRectangleObject(env);
                GASRect r(TwipsToPixels(pScale9Grid->x), TwipsToPixels(pScale9Grid->y),
                          TwipsToPixels(pScale9Grid->x + pScale9Grid->w),
                          TwipsToPixels(pScale9Grid->y + pScale9Grid->h));
                rect->SetProperties(env, r);
                val->SetAsObject(rect);
            }
            else
                val->SetUndefined();
            return true;
        }
        break;
    }
    return false;
}

// FUNCTION: 0x009712E0
inline bool GFxButtonCharacter::OnKeyEvent(const GFxEventId &id, int *pkeyMask)
{
    GASEnvironment *penv = GetASEnvironment();
    GASStringContext *psc = penv->GetSC();
    GASString handlerName = id.GetFunctionName(psc);
    if (handlerName.GetSize() > 0)
    {
        GASValue method;
        if (id.Id == GFxEventId::Event_KeyDown || id.Id == GFxEventId::Event_KeyUp)
        {
            if (GetMemberRaw(psc, handlerName, &method) && penv->GetVersion() >= 6 &&
                GetMovieRoot()->IsKeyboardFocused(this))
            {
                GFxMovieRoot::ActionEntry *pe = GetMovieRoot()->InsertEmptyAction();
                if (pe)
                    pe->SetAction(this, id);
            }
        }
    }

    if (id.Id == GFxEventId::Event_KeyDown)
    {
        if (!(*pkeyMask & GFxCharacter::KeyMask_KeyPress))
        {
            if (OnButtonEvent(GFxEventId(GFxEventId::Event_KeyPress, id.KeyCode, id.AsciiCode)))
                *pkeyMask |= GFxCharacter::KeyMask_KeyPress;
        }
        GFxMovieRoot *proot = GetMovieRoot();
        if (proot->IsFocused(this) && proot->IsShowingRect &&
            (id.KeyCode == GFxKey::Return || id.KeyCode == GFxKey::Space))
        {
            OnButtonEvent(GFxEventId::Event_Press);
            GPtr<GFxButtonCharacter> holdThis = this;
            GetMovieRoot()->Advance(0.0f, 0);
            OnButtonEvent(GFxEventId::Event_Release);
        }
    }
    return true;
}

// FUNCTION: 0x00971580
inline GRectF GFxButtonCharacter::GetBounds(const Matrix &transform) const
{
    GRectF bound(0);
    bool boundSet = false;
    for (UInt i = 0; i < pDef->ButtonRecords.size(); ++i)
    {
        if (pDef->ButtonRecords[i].MatchMouseState(MouseState))
        {
            GRectF r;
            r = vf73(transform, i);
            if (!r.IsNull())
            {
                if (!boundSet)
                {
                    boundSet = true;
                    bound = r;
                }
                else
                    bound.Union(r);
            }
        }
    }
    return bound;
}

// FUNCTION: 0x00971720
inline GRectF GFxButtonCharacter::GetRectBounds(const Matrix &transform) const
{
    GRectF bound(0);
    bool boundSet = false;
    for (UInt i = 0; i < pDef->ButtonRecords.size(); ++i)
    {
        GRectF r;
        r = GetRectBoundsOfRecord(transform, i);
        if (!r.IsNull())
        {
            if (!boundSet)
            {
                boundSet = true;
                bound = r;
            }
            else
                bound.Union(r);
        }
    }
    return bound;
}

// The union of the bounds of the records shown in a mouse state (3 hit test,
// 2 down, 1 over, 0 up).
// FUNCTION: 0x00971870
inline GRectF GFxButtonCharacter::vf74(const Matrix &transform, UInt state) const
{
    GRectF result(0);
    for (UInt i = 0; i < pDef->ButtonRecords.size(); i++)
    {
        const GFxButtonRecord &rec = pDef->ButtonRecords[i];
        if ((state == 3 && (rec.Flags & GFxButtonRecord::Flag_HitTest)) ||
            (state == 2 && (rec.Flags & GFxButtonRecord::Flag_Down)) ||
            (state == 1 && (rec.Flags & GFxButtonRecord::Flag_Over)) ||
            (state == 0 && (rec.Flags & GFxButtonRecord::Flag_Up)))
        {
            GRectF r(0);
            r = vf73(transform, i);
            if (!r.IsNull())
            {
                if (result.IsNull())
                    result = r;
                else
                    result.Union(r);
            }
        }
    }
    return result;
}

// FUNCTION: 0x00971A30
inline GFxButtonCharacter::~GFxButtonCharacter()
{
    delete pScale9Grid;
}

// From src/ThirdParty_Scaleform/0x00971A90_GFxButtonCharacter_OnButtonEvent.cpp
// FUNCTION: 0x00971A90
inline bool GFxButtonCharacter::OnButtonEvent(const GFxEventId &event)
{
    if (!GetEnabled())
        return false;

    GFxButtonRecord::MouseState prevState = MouseState;
    bool handled = false;
    if (event.RollOverCnt == 0)
    {
        switch (event.Id)
        {
        case GFxEventId::Event_RollOver:
        case GFxEventId::Event_Release:
            MouseState = GFxButtonRecord::MOUSE_OVER;
            break;
        case GFxEventId::Event_Press:
        case GFxEventId::Event_DragOver:
            MouseState = GFxButtonRecord::Event_MouseDown;
            break;
        case GFxEventId::Event_RollOut:
        case GFxEventId::Event_ReleaseOutside:
            MouseState = GFxButtonRecord::Event_MouseUp;
            break;
        case GFxEventId::Event_DragOut:
            if (GetTrackAsMenu())
                MouseState = GFxButtonRecord::Event_MouseUp;
            else
                MouseState = GFxButtonRecord::MOUSE_OVER;
            break;
        default:
            break;
        }

        int c = 0;
        int keyCode = 0;
        if (event.Id == GFxEventId::Event_RollOver)
            c = GFxButtonAction::IDLE_TO_OVER_UP;
        else if (event.Id == GFxEventId::Event_RollOut)
            c = GFxButtonAction::OVER_UP_TO_IDLE;
        else if (event.Id == GFxEventId::Event_Press)
            c = GFxButtonAction::OVER_UP_TO_OVER_DOWN;
        else if (event.Id == GFxEventId::Event_Release)
            c = GFxButtonAction::OVER_DOWN_TO_OVER_UP;
        else if (event.Id == GFxEventId::Event_DragOut)
            c = GFxButtonAction::OVER_DOWN_TO_OUT_DOWN;
        else if (event.Id == GFxEventId::Event_DragOver)
            c = GFxButtonAction::OUT_DOWN_TO_OVER_DOWN;
        else if (event.Id == GFxEventId::Event_ReleaseOutside)
            c = GFxButtonAction::OUT_DOWN_TO_IDLE;
        else if (event.Id == GFxEventId::Event_KeyPress)
            keyCode = event.ConvertToButtonKeyCode();

        SwitchState(prevState);

        GFxSprite *parent = pParent ? pParent->ToSprite() : 0;
        if (parent)
        {
            for (UInt i = 0; i < pDef->ButtonActions.size(); i++)
            {
                if ((pDef->ButtonActions[i].Conditions & c & 0xFFFF01FF) ||
                    (keyCode > 0 && ((pDef->ButtonActions[i].Conditions >> 9) & 0x7F) == keyCode))
                {
                    GASStringContext *psc = parent->GetASEnvironment()->GetSC();
                    UPInt n = pDef->ButtonActions[i].Actions.size();
                    for (UPInt j = 0; j < n; j++)
                    {
                        if (!pDef->ButtonActions[i].Actions[j]->IsNull())
                        {
                            GPtr<GASActionBuffer> pbuff = *new GASActionBuffer(psc, pDef->ButtonActions[i].Actions[j]);
                            parent->AddActionBuffer(pbuff);
                        }
                    }
                    if (n > 0)
                        handled = true;
                }
            }
        }
    }

    GASEnvironment *penv = GetASEnvironment();
    if (penv)
    {
        GASStringContext *psc = penv->GetSC();
        GASString funcName = event.GetFunctionName(psc);
        if (funcName.GetSize() > 0)
        {
            GASValue method;
            if (GetMemberRaw(psc, funcName, &method))
            {
                handled = true;
                GFxMovieRoot::ActionEntry *pe = GetMovieRoot()->InsertEmptyAction();
                if (pe)
                    pe->SetAction(this, event);
            }
        }
    }
    return handled;
}

// FUNCTION: 0x00971E90
GFxCharacter *GFxButtonCharacterDef::CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id,
                                                             GFxMovieDefImpl *binding)
{
    return new GFxButtonCharacter(this, binding, parent, id);
}

// === FROM GASButtonObject.cpp ===

// FUNCTION: 0x00972210
GFxButtonCharacterDef::GFxButtonCharacterDef() : Sound(0), pScale9Grid(0)
{
}

// FUNCTION: 0x00972250 GFxButtonCharacterDef::GetResourceTypeCode

// FUNCTION: 0x00972260
GFxButtonCharacterDef::~GFxButtonCharacterDef()
{
    delete Sound;
    delete pScale9Grid;
}

extern const GASNameFunction g_gasButtonFunctionTable[];

// FUNCTION: 0x0096EE10 GASPrototype<GASButtonObject,GASEnvironment>::SetConstructor

// FUNCTION: 0x00971EE0 GASPrototype<GASButtonObject,GASEnvironment>::GASPrototype

// FUNCTION: 0x00971FF0 GASPrototype<GASButtonObject,GASEnvironment>::GetMemberRaw

// Shared ICF stub (0x005BDCF0).
void GASButtonProto::GlobalCtor(const GASFnCall &)
{
}

// FUNCTION: 0x009722C0
GASButtonProto::GASButtonProto(GASStringContext *context, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASButtonObject>(context, prototype, constructor)
{
    InitFunctionMembers(context, g_gasButtonFunctionTable, prototype);
    SetMemberRaw(context, context->GetBuiltin(GASBuiltin_useHandCursor), GASValue(true),
                 GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_DontEnum);
}

// FUNCTION: 0x00972340
GASFunctionRef GASButtonCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASButtonCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASButtonProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_Button, proto);
    pgc->pGlobal->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_Button), GASValue(ctor));
    return ctor;
}

// FUNCTION: 0x0096F340 std::garray<GFxButtonCharacterDef::GFxSoundEnvelope>::resize_impl

const GASNameFunction g_gasButtonFunctionTable[] = {{"getDepth", &GFxASCharacter::CharacterGetDepth}, {0, 0}};

// FUNCTION: 0x009724B0 GFxButtonCharacterDef::`scalar deleting destructor'
