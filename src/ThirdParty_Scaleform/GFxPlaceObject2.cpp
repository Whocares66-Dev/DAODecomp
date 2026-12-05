// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxLoadProcess.h"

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

// FUNCTION: 0x009536C0
void GFxPlaceObject2::InitializeToAdd(const GFxCharPosInfo &posInfo)
{
    TagType = GFxTag_PlaceObject;
    Pos = posInfo;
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

// From src/ThirdParty_Scaleform/0x009585D0_FUN_009585D0.cpp
// FUNCTION: 0x009585D0
void GFxPlaceObject2::Read(GFxLoadProcess *p, GFxTagType tagType)
{
    GFxStream *pin = p->GetStream();
    Read(pin, tagType, p->GetVersion());
}
