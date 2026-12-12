// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxCharacter.h"
#include "GFxFontCacheManager.h"
#include "gfx/GMatrix2D.h"
#include "gfx/GMath.h"
#include "gfx/GMemory.h"
#include "gfx/GFxFilterDesc.h"
#include "gfx/GFxStream.h"
#include <math.h>
#include <string.h>

// FUNCTION: 0x009D6830
GFxDisplayContext::~GFxDisplayContext()
{
}

static const GFxState::StateType g_gfxDisplayStateTypes[5] = {
    GFxState::State_RenderConfig, GFxState::State_GradientParams,
    GFxState::State_ImageCreator, GFxState::State_FontCacheManager,
    GFxState::State_Log,
};

struct GFxDisplayContextInit : public GFxDisplayContext
{
    void Init(const GFxSharedState *pstate, GFxResourceWeakLib *plib, GFxResourceBinding *pbinding, Float pixelScale,
              const Matrix &viewportMatrix);
};

// From src/ThirdParty_Scaleform/0x009D68A0_FUN_009D68A0.cpp
// FUNCTION: 0x009D68A0
void GFxDisplayContextInit::Init(const GFxSharedState *pstate, GFxResourceWeakLib *plib, GFxResourceBinding *pbinding,
                                 Float pixelScale, const Matrix &viewportMatrix)
{
    GFxState *states[5] = {0, 0, 0, 0, 0};
    pstate->GetStatesAddRef(states, g_gfxDisplayStateTypes, 5);
    pRenderConfig = *static_cast<GFxRenderConfig *>(states[0]);
    pGradientParams = *static_cast<GFxGradientParams *>(states[1]);
    pImageCreator = *static_cast<GFxImageCreator *>(states[2]);
    pFontCacheManager = *static_cast<GFxFontCacheManager *>(states[3]);
    pLog = *static_cast<GFxLog *>(states[4]);
    pWeakLib = plib;
    PixelScale = pixelScale;
    pRenderStats = 0;
    MaskRenderCount = 0;
    MaskStackIndex = 0;
    MaskStackIndexMax = 0;
    pResourceBinding = pbinding;
    ViewportMatrix = viewportMatrix;
}

// FUNCTION: 0x009D69C0
void GFxDisplayContext::PushAndDrawMask(GFxCharacter *pmask)
{
    GRenderer *renderer = GetRenderer();
    renderer->BeginSubmitMask(MaskStackIndex != 0 ? GRenderer::Mask_Increment : GRenderer::Mask_Clear);
    if (MaskStackIndex < Mask_MaxStackSize)
        MaskStack[MaskStackIndex] = pmask;
    MaskStackIndex++;
    MaskStackIndexMax++;
    MaskRenderCount++;
    renderer->PushBlendMode(pmask->GetBlendMode());
    pmask->Display(*this);
    renderer->PopBlendMode();
    MaskRenderCount--;
    renderer->EndSubmitMask();
}

// FUNCTION: 0x009D6A40
void GFxDisplayContext::PopMask()
{
    if (--MaskStackIndex == 0)
    {
        GetRenderer()->DisableMask();
        MaskStackIndexMax = 0;
    }
}

// From src/ThirdParty_Scaleform/0x009D6A60_FUN_009D6A60.cpp
// FUNCTION: 0x009D6A60
GFxDisplayContext::GFxDisplayContext(const GFxSharedState *pstate, GFxResourceWeakLib *plib,
                                     GFxResourceBinding *pbinding, Float pixelScale, const Matrix &viewportMatrix)
{
    static_cast<GFxDisplayContextInit *>(this)->Init(pstate, plib, pbinding, pixelScale, viewportMatrix);
}

// FUNCTION: 0x009D6AB0 GFxFilterDesc::operator=

// Both SWF fixed-point formats use four fractional bits in the filter descriptor.
template <unsigned FractionBits, class T> static inline UInt8 FixedTo44(T value)
{
    UInt32 hi = value >> FractionBits;
    if (hi > 15)
        hi = 15;
    return UInt8(((value >> (FractionBits - 4)) & 0xf) | (hi << 4));
}

static inline UInt8 DecodeFilterFlags(UInt8 b)
{
    UInt8 f = 0;
    if (b & 0x40)
        f |= GFxFilterDesc::KnockOut;
    if (!(b & 0x20))
        f |= GFxFilterDesc::HideObject;
    if ((b & 0x0f) > 1)
        f |= GFxFilterDesc::FineBlur;
    return f;
}

static inline Float Fixed16ToFloat(SInt32 value)
{
    return Float(value * (1.0 / 65536.0));
}

// FUNCTION: 0x009D6AF0
UInt GFx_LoadFilters(GFxStream *pin, GFxFilterDesc *pfilters)
{
    UInt8 numFilters = pin->ReadU8();
    pin->LogParse("  filter count: %d\n", numFilters);
    UInt count = 0;

    if (numFilters)
    {
        GFxFilterDesc *pcur = pfilters;
        while (numFilters--)
        {
            UInt code = pin->ReadU8();
            GFxFilterDesc filter;
            filter.Clear();
            filter.Flags = UInt8(code);

            UInt skip = 0;
            switch (code)
            {
            case GFxFilterDesc::Filter_DropShadow:
                pin->ReadRgba(&filter.Color);
                filter.BlurX = FixedTo44<16>(pin->ReadU32());
                filter.BlurY = FixedTo44<16>(pin->ReadU32());
                {
                    Float angle = Float(Double(Fixed16ToFloat(pin->ReadS32())) * 1800.0 / Float(GFC_MATH_PI));
                    filter.Angle = SInt16(fmod(Double(angle), 3600.0));
                    Float dist = Fixed16ToFloat(pin->ReadS32());
                    filter.Distance = SInt16(Double(dist) * 20.0);
                }
                filter.Strength = FixedTo44<8>(pin->ReadU16());
                filter.Flags |= DecodeFilterFlags(pin->ReadU8());
                if (pfilters && count < GFxFilterDesc::MaxFilters)
                {
                    count++;
                    *pcur++ = filter;
                }
                break;
            case GFxFilterDesc::Filter_Blur:
                filter.BlurX = FixedTo44<16>(pin->ReadU32());
                filter.BlurY = FixedTo44<16>(pin->ReadU32());
                {
                    UInt8 b = pin->ReadU8();
                    filter.Flags |= ((b & 0xf8) > 8) ? GFxFilterDesc::FineBlur : 0;
                }
                if (pfilters && count < GFxFilterDesc::MaxFilters)
                {
                    count++;
                    *pcur++ = filter;
                }
                break;
            case GFxFilterDesc::Filter_Glow:
                pin->ReadRgba(&filter.Color);
                filter.BlurX = FixedTo44<16>(pin->ReadU32());
                filter.BlurY = FixedTo44<16>(pin->ReadU32());
                filter.Strength = FixedTo44<8>(pin->ReadU16());
                filter.Flags |= DecodeFilterFlags(pin->ReadU8());
                if (pfilters && count < GFxFilterDesc::MaxFilters)
                {
                    count++;
                    *pcur++ = filter;
                }
                break;
            case GFxFilterDesc::Filter_Bevel:
                skip = 27;
                break;
            case GFxFilterDesc::Filter_GradientGlow:
                skip = pin->ReadU8() * 5 + 19;
                break;
            case GFxFilterDesc::Filter_Convolution: {
                UInt mx = pin->ReadU8();
                UInt my = pin->ReadU8();
                skip = mx * my * 4 + 13;
                break;
            }
            case GFxFilterDesc::Filter_AdjustColor:
                skip = 80;
                break;
            case GFxFilterDesc::Filter_GradientBevel:
                skip = pin->ReadU8() * 5 + 19;
                break;
            default:
                pin->LogParse("Unknown filter code %d\n", code);
                break;
            }
            while (skip--)
                pin->ReadU8();
        }
    }
    return count;
}
