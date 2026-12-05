// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxFontCacheManager.h"
#include "gfx/GMatrix2D.h"
#include "gfx/GMemory.h"
#include "gfx/GFxFilterDesc.h"
#include "gfx/GFxStream.h"
#include <math.h>
#include <string.h>

// FUNCTION: 0x009D6830
GFxDisplayContext::~GFxDisplayContext()
{
}

extern "C" void _ReadWriteBarrier(void);

extern const GFxState::StateType g_gfxDisplayStateTypes[5];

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
    _ReadWriteBarrier();
    pGradientParams = *static_cast<GFxGradientParams *>(states[1]);
    _ReadWriteBarrier();
    pImageCreator = *static_cast<GFxImageCreator *>(states[2]);
    _ReadWriteBarrier();
    pFontCacheManager = *static_cast<GFxFontCacheManager *>(states[3]);
    _ReadWriteBarrier();
    pLog = *static_cast<GFxLog *>(states[4]);
    pWeakLib = plib;
    (volatile Float &)PixelScale = pixelScale;
    pRenderStats = 0;
    MaskRenderCount = 0;
    MaskStackIndex = 0;
    MaskStackIndexMax = 0;
    pResourceBinding = pbinding;
    ViewportMatrix = viewportMatrix;
}

#pragma intrinsic(_ReadWriteBarrier)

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
static void Emit_GFxFilterDesc_Assign(GFxFilterDesc *dst, const GFxFilterDesc &src)
{
    *dst = src;
}

__declspec(selectany) void (*keep_GFxFilterDesc_Assign)(GFxFilterDesc *,
                                                        const GFxFilterDesc &) = Emit_GFxFilterDesc_Assign;

static __forceinline UInt8 GFx_ReadFixed16As44(GFxStream *pin)
{
    UInt32 v = pin->ReadU32();
    UInt32 hi = v >> 16;
    if (hi > 15)
        hi = 15;
    return UInt8(((v >> 12) & 0xf) | (hi << 4));
}

static __forceinline UInt8 GFx_ReadFixed8As44(GFxStream *pin)
{
    UInt16 v = pin->ReadU16();
    UInt32 hi = v >> 8;
    if (hi > 15)
        hi = 15;
    return UInt8(((v >> 4) & 0xf) | (hi << 4));
}

static __forceinline UInt8 GFx_ReadFilterFlags(GFxStream *pin)
{
    UInt8 b = pin->ReadU8();
    UInt8 f = 0;
    if (b & 0x40)
        f |= GFxFilterDesc::KnockOut;
    if (!(b & 0x20))
        f |= GFxFilterDesc::HideObject;
    if ((b & 0x0f) > 1)
        f |= GFxFilterDesc::FineBlur;
    return f;
}

static __forceinline Float GFx_ReadFixed(GFxStream *pin)
{
    return Float(SInt32(pin->ReadU32()) * (1.0 / 65536.0));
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
                filter.BlurX = GFx_ReadFixed16As44(pin);
                filter.BlurY = GFx_ReadFixed16As44(pin);
                {
                    Float angle = Float(Double(GFx_ReadFixed(pin)) * 1800.0 / 3.1415927410125732);
                    filter.Angle = SInt16(fmod(Double(angle), 3600.0));
                    Float dist = GFx_ReadFixed(pin);
                    filter.Distance = SInt16(Double(dist) * 20.0);
                }
                filter.Strength = GFx_ReadFixed8As44(pin);
                filter.Flags |= GFx_ReadFilterFlags(pin);
                if (pfilters && count < GFxFilterDesc::MaxFilters)
                {
                    count++;
                    *pcur++ = filter;
                }
                break;
            case GFxFilterDesc::Filter_Blur:
                filter.BlurX = GFx_ReadFixed16As44(pin);
                filter.BlurY = GFx_ReadFixed16As44(pin);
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
                filter.BlurX = GFx_ReadFixed16As44(pin);
                filter.BlurY = GFx_ReadFixed16As44(pin);
                filter.Strength = GFx_ReadFixed8As44(pin);
                filter.Flags |= GFx_ReadFilterFlags(pin);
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
