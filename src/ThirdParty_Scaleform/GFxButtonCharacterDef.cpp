// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GTLTypes.h"
#include "gfx/GFxButton.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxButtonCharacter.h"
#include "gfx/GFxMovieDef.h"

// FUNCTION: 0x009106D0 GFxButtonCharacterDef::GetBoundsLocal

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

// Emits GFxButtonCharacterDef::GetResourceTypeCode (returns
// MakeTypeCode(RT_ButtonDef) = 0x8100, GFxResource slot 2).
#pragma inline_depth(0)
UInt ForceEmit_GFxButtonCharacterDef_GetResourceTypeCode(const GFxButtonCharacterDef *def)
{
    return def->GFxButtonCharacterDef::GetResourceTypeCode();
}
#pragma inline_depth()

// FUNCTION: 0x00971E90
GFxCharacter *GFxButtonCharacterDef::CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id,
                                                             GFxMovieDefImpl *binding)
{
    return new GFxButtonCharacter(this, binding, parent, id);
}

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

// FUNCTION: 0x009724B0 GFxButtonCharacterDef::`scalar deleting destructor'

// FUNCTION: 0x00910220 GFxLoadProcess::Tell

// FUNCTION: 0x00910180 GFxLoadProcess::ReadU8

// FUNCTION: 0x0096F3B0 std::garray<GFxButtonRecord>::resize_impl
// FUNCTION: 0x0096FA80 GFxButtonCharacterDef::GFxButtonSoundDef::GFxButtonSoundDef
