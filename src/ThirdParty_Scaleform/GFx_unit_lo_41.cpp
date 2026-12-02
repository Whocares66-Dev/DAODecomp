// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxFilterDesc.h"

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
