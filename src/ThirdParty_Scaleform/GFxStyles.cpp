// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GFxGradientImageResourceKey.h"
#include "GFxGradientImageResourceCreator.h"
#include "gfx/GRenderer.h"
#include "gfx/GImage.h"
#include "gfx/GFxStyles.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxGradientRamp.h"
#include "GFxImageCreator.h"
#include "gfx/GRefCount.h"
#include <new>

#ifdef GFC_ASSERT_ON_GRADIENT_BITMAP_GEN
#define GASSERT_ON_GRADIENT_BITMAP_GEN GASSERT(0)
#else
#define GASSERT_ON_GRADIENT_BITMAP_GEN ((void)0)
#endif

// FUNCTION: 0x00AD4650 `dynamic initializer for 'g_gfxGradientImageResourceCreator''
// FUNCTION: 0x00AD9210 `dynamic atexit destructor for 'g_gfxGradientImageResourceCreator''
GFxGradientImageResourceCreator g_gfxGradientImageResourceCreator;

// The gradient key interface object (0x00C1B7B0). Its class has the implicit
// destructor, so the compiler makes its deleting destructor (with the vftable)
// and the atexit destructor of this object.
// FUNCTION: 0x00AD4660 `dynamic initializer for 'g_GFxGradientImageResourceKey''
// FUNCTION: 0x00AD9220 `dynamic atexit destructor for 'g_GFxGradientImageResourceKey''
GFxGradientImageResourceKey g_GFxGradientImageResourceKey;

GFxGradientRecord::GFxGradientRecord() : Ratio(0)
{
}

// FUNCTION: 0x009CE190 GFxLoadProcess::ReadU16

// FUNCTION: 0x009CE1E0
void GFxGradientRecord::Read(GFxLoadProcess *pArg, GFxTagType tagTypeArg)
{
    Ratio = pArg->ReadU8();
    pArg->ReadRgbaTag(&Color, tagTypeArg);
}

// FUNCTION: 0x009CE240
GFxGradientData::~GFxGradientData()
{
    if (pRecords)
        GFREE(pRecords);
}

// FUNCTION: 0x009CE260
size_t GFxGradientData::GetHashCode() const
{
    size_t hashCode = Type;
    for (UInt i = 0; i < RecordCount; ++i)
        hashCode ^= (*this)[i].GetHashCode();
    return hashCode;
}

// FUNCTION: 0x009CE290
GFxResourceData GFxGradientData::CreateGradientResourceData()
{
    return GFxResourceData(&g_gfxGradientImageResourceCreator, this);
}

// FUNCTION: 0x009CE2C0
GFxResourceKey GFxGradientData::CreateGradientKey()
{
    return GFxResourceKey(&g_GFxGradientImageResourceKey, this);
}

#ifdef GFX_ADAPTIVE_GRADIENT_SIZE
const UInt GFxGradientData_RadialGradientSizeTable[] = {16,  16,  32,  32,  64,  64,  64,  128, 128,
                                                        128, 128, 128, 128, 256, 256, 256, 256, 256};
#endif

// FUNCTION: 0x009CE2F0
Float GFocalRadialGradient::Calculate(Float xArg, Float yArg) const
{
    Float dxVar = xArg - FocusX;
    Float dyVar = yArg - FocusY;
    Float d2Var = dxVar * FocusY - dyVar * FocusX;
    Float d3Var = Radius2 * (dxVar * dxVar + dyVar * dyVar) - d2Var * d2Var;
    return (dxVar * FocusX + dyVar * FocusY + sqrtf(fabsf(d3Var))) * Multiplier;
}

// FUNCTION: 0x009CE380
void GFocalRadialGradient::updateValues()
{
    Float fx2Var = FocusX * FocusX;
    Float fy2Var = FocusY * FocusY;
    Radius2 = Radius * Radius;
    Float dVar = Radius2 - (fx2Var + fy2Var);
    if (dVar == 0)
    {
        if (FocusX != 0)
        {
            if (FocusX < 0)
                FocusX += 1;
            else
                FocusX -= 1;
        }
        if (FocusY != 0)
        {
            if (FocusY < 0)
                FocusY += 1;
            else
                FocusY -= 1;
        }
        fx2Var = FocusX * FocusX;
        fy2Var = FocusY * FocusY;
        dVar = Radius2 - (fx2Var + fy2Var);
    }
    Multiplier = Radius / dVar;
}

// FUNCTION: 0x009CE450
UByte GFxGradientRamp::applyGamma(UInt16 vArg, Float gammaArg)
{
    return static_cast<UByte>(floor(pow(vArg / 65535.0f, gammaArg) * 255.0f + 0.5f));
}

#ifdef GFX_ADAPTIVE_GRADIENT_SIZE
static inline void UpdateMaxGradientSlope(Float &maximum, UByte from, UByte to, Float distance)
{
    const Float slope = abs(from - to) / distance;
    if (slope > maximum)
        maximum = slope;
}
#endif

// FUNCTION: 0x009CE4D0
UInt GFxGradientData::ComputeRadialGradientImageSize(GFxGradientParams *params) const
{
    UInt imageSize = 0;

    if (params && !params->IsAdaptive())
    {
        imageSize = params->GetRadialImageSize() ? params->GetRadialImageSize() : GFX_GRADIENT_SIZE_DEFAULT;
    }

#ifdef GFX_ADAPTIVE_GRADIENT_SIZE
    if (imageSize == 0)
    {
        Float maxSlope = 0;
        for (UInt i = 1; i < GetRecordCount(); ++i)
        {
            const GFxGradientRecord &left = (*this)[i - 1];
            const GFxGradientRecord &right = (*this)[i];
            const Float distance = static_cast<Float>(right.Ratio) - left.Ratio;
            if (distance > 0)
            {
                UpdateMaxGradientSlope(maxSlope, left.Color.GetRed(), right.Color.GetRed(), distance);
                UpdateMaxGradientSlope(maxSlope, left.Color.GetGreen(), right.Color.GetGreen(), distance);
                UpdateMaxGradientSlope(maxSlope, left.Color.GetBlue(), right.Color.GetBlue(), distance);
                UpdateMaxGradientSlope(maxSlope, left.Color.GetAlpha(), right.Color.GetAlpha(), distance);
            }
        }

        if (maxSlope == 0)
            return GFX_GRADIENT_SIZE_DEFAULT;

        if (LinearRGB)
            maxSlope *= 1.5f;

        if (Type == GFxFill_FocalPointGradient)
        {
            const Float focus = fabsf(FocalRatio);
            if (focus > 0.5f)
                maxSlope /= 1.01f - focus;
        }

        if (maxSlope < 0)
            maxSlope = 0;

        maxSlope = sqrtf((maxSlope + 0.18f) * 5);
        UInt index = static_cast<UInt>(maxSlope);
        const UInt count =
            sizeof(GFxGradientData_RadialGradientSizeTable) / sizeof(GFxGradientData_RadialGradientSizeTable[0]);
        if (index >= count)
            index = count - 1;
        return GFxGradientData_RadialGradientSizeTable[index];
    }
    return imageSize;
#else
    return imageSize ? imageSize : GFX_GRADIENT_SIZE_DEFAULT;
#endif
}

// FUNCTION: 0x009CEB60
GFxFillStyle::~GFxFillStyle()
{
    if (IsGradientFill() && pGradientData)
        pGradientData->Release();
}

// FUNCTION: 0x009CEB90
void GFxFillStyle::SetFillType(GFxFillType typeArg)
{
    if (IsGradientFill() && pGradientData)
        pGradientData->Release();

    GASSERT(typeArg <= 255);
    Type = static_cast<UByte>(typeArg);
}

// FUNCTION: 0x009CEBD0
GFxLineStyle::GFxLineStyle()
{
    MiterSize = 1.0f;
    Width = 0;
    pComplexFill = 0;
    StyleFlags = 0;
}

// FUNCTION: 0x009CEC10
bool GFxGradientData::SetRecordCount(UInt16 countArg)
{
    if (countArg == RecordCount)
        return true;

    GFxGradientRecord *newRecordsVar = 0;
    if (countArg)
    {
        newRecordsVar = static_cast<GFxGradientRecord *>(GALLOC(sizeof(GFxGradientRecord) * countArg));
        if (!newRecordsVar)
            return false;
    }

    if (pRecords)
    {
        UInt copyCountVar = GTL::gmin(countArg, RecordCount);
        for (UInt iVar = 0; iVar < copyCountVar; iVar++)
            newRecordsVar[iVar] = pRecords[iVar];
        GFREE(pRecords);
    }

    pRecords = newRecordsVar;
    RecordCount = countArg;
    return true;
}

// FUNCTION: 0x009CECB0
bool GFxGradientData::operator==(const GFxGradientData &otherArg) const
{
    if ((RecordCount != otherArg.RecordCount) || (Type != otherArg.Type) || (FocalRatio != otherArg.FocalRatio) ||
        (LinearRGB != otherArg.LinearRGB))
        return false;

    for (UInt i = 0; i < RecordCount; ++i)
        if ((*this)[i] != otherArg[i])
            return false;
    return true;
}

// FUNCTION: 0x009CED30 GFxResourceData::DataInterface::AddRef

// FUNCTION: 0x009CED40
GFxResourceKey::KeyType GFxGradientImageResourceKey::GetKeyType(GFxResourceKey::KeyHandle) const
{
    return GFxResourceKey::Key_Gradient;
}

static inline GFxGradientData *GradientFromKey(GFxResourceKey::KeyHandle data)
{
    return static_cast<GFxGradientData *>(data);
}

// FUNCTION: 0x009CED50
size_t GFxGradientImageResourceKey::GetHashCode(GFxResourceKey::KeyHandle hdata) const
{
    return GradientFromKey(hdata)->GetHashCode();
}

// FUNCTION: 0x009CED60
bool GFxGradientImageResourceKey::KeyEquals(GFxResourceKey::KeyHandle hdata, const GFxResourceKey &other)
{
    if (this != other.GetKeyInterface())
        return false;
    return *GradientFromKey(hdata) == *GradientFromKey(other.GetKeyData());
}

// FUNCTION: 0x009CED80
GFxFillStyle::GFxFillStyle()
{
    Type = GFxFill_Solid;
    FillFlags = FF_HasAlpha;
    RawColor = 0;
}

// FUNCTION: 0x009CEDB0
GFxFillStyle &GFxFillStyle::operator=(const GFxFillStyle &srcArg)
{
    if (srcArg.IsGradientFill() && srcArg.pGradientData)
        srcArg.pGradientData->AddRef();
    if (IsGradientFill() && pGradientData)
        pGradientData->Release();

    Type = srcArg.Type;
    FillFlags = srcArg.FillFlags;

    pGradientData = srcArg.pGradientData;
    GCOMPILER_ASSERT(sizeof(GFxGradientData *) >= sizeof(RawColor));

    pImage = srcArg.pImage;
    ImageMatrix = srcArg.ImageMatrix;

    return *this;
}

// FUNCTION: 0x009CEE50
void GFxFillStyle::SetImageFill(GFxFillType fillTypeArg, GFxImageResource *imageArg, const GRenderer::Matrix &mtxArg)
{
    SetFillType(fillTypeArg);
    GASSERT(IsImageFill());

    FillFlags = FF_HasAlpha;
    ImageMatrix = mtxArg;
    ImageMatrix.AppendScaling(20);
    pImage = imageArg;
}

// FUNCTION: 0x009CEEF0
void GFxFillStyle::SetGradientFill(GFxFillType fillTypeArg, GFxGradientData *gradientDataArg,
                                   const GRenderer::Matrix &mtxArg)
{
    if (!(IsGradientFill() && gradientDataArg == pGradientData))
    {
        SetFillType(fillTypeArg);
        GASSERT(gradientDataArg->GetFillType() == fillTypeArg);
        GASSERT(IsGradientFill());

        pGradientData = gradientDataArg;
        if (pGradientData)
            pGradientData->AddRef();
    }

    ImageMatrix = mtxArg;
    ImageMatrix.M_[0][2] = PixelsToTwips(ImageMatrix.M_[0][2]);
    ImageMatrix.M_[1][2] = PixelsToTwips(ImageMatrix.M_[1][2]);
}

// FUNCTION: 0x009CEF70
GFxLineStyle::~GFxLineStyle()
{
    delete pComplexFill;
}

// FUNCTION: 0x009CEF90
GFxFillStyle *GFxLineStyle::CreateComplexFill()
{
    if (pComplexFill == 0)
        pComplexFill = new GFxFillStyle;
    return pComplexFill;
}

// FUNCTION: 0x009CEFC0
void GFxLineStyle::Apply(GRenderer *prenderer) const
{
    prenderer->LineStyleColor(Color);
}

// FUNCTION: 0x009CEFE0
GFxGradientData::GFxGradientData(GFxFillType type, UInt16 recordCount, bool linearRgb)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    Type = static_cast<UByte>(type);
    pRecords = 0;
    RecordCount = 0;
    SetRecordCount(recordCount);
    FocalRatio = 0.0f;
    LinearRGB = linearRgb;
}

static inline UInt16 InterpolateChannel(UInt16 start, UInt16 end, int ratio, int maxRatio)
{
    return static_cast<UInt16>(start + (end - start) * ratio / maxRatio);
}

// FUNCTION: 0x009CF030
GColor GFxGradientRamp::blendColors(const ColorType &from, const ColorType &to, int ratio, int maxRatio, Float gamma)
{
    const int alphaScale = (maxRatio << 8) | maxRatio;
    return GColor(applyGamma(InterpolateChannel(from.r, to.r, ratio, maxRatio), gamma),
                  applyGamma(InterpolateChannel(from.g, to.g, ratio, maxRatio), gamma),
                  applyGamma(InterpolateChannel(from.b, to.b, ratio, maxRatio), gamma),
                  UByte(from.a + (to.a - from.a) * ratio / alphaScale));
}

// FUNCTION: 0x009CF0F0
void GFxGradientRamp::Init(const GFxGradientRecord *colorStopsArg, unsigned numColorsArg, Float gammaArg)
{
    unsigned iVar;
    const GFxGradientRecord *stops;
    {
        // Construct the fallback only for empty input and keep it alive through the solid fill.
        UInt32 storage[sizeof(GFxGradientRecord) / sizeof(UInt32)];
        if (numColorsArg == 0 || colorStopsArg == 0)
        {
            void *memory = storage;
            GFxGradientRecord *fallback = static_cast<GFxGradientRecord *>(memory);
            ::new (fallback) GFxGradientRecord;
            fallback->Ratio = 0;
            fallback->Color = 0xFF000000;
            numColorsArg = 1;
            colorStopsArg = fallback;
        }

        if (numColorsArg > 1)
            stops = colorStopsArg;
        else
        {
            for (iVar = 0; iVar < RampSize; iVar++)
            {
                Ramp[iVar] = colorStopsArg[0].Color;
            }
            return;
        }
    }
    {
        UInt16 gammaDirVar[RampSize];
        Float gammaInvVar = 1;

        if (gammaArg == 1)
        {
            for (iVar = 0; iVar < RampSize; iVar++)
            {
                gammaDirVar[iVar] = UInt16((iVar << 8) | iVar);
            }
        }
        else
        {
            for (iVar = 0; iVar < RampSize; iVar++)
            {
                gammaDirVar[iVar] = static_cast<UInt16>(floor(pow(iVar / 255.0f, gammaArg) * 65535.0f + 0.5f));
            }
            gammaInvVar = 1 / gammaArg;
        }

        unsigned startVar = stops[0].Ratio;
        unsigned endVar = 0;
        GColor cVar = stops[0].Color;
        for (iVar = 0; iVar < startVar; iVar++)
        {
            Ramp[iVar] = cVar;
        }
        for (iVar = 1; iVar < numColorsArg; iVar++)
        {
            endVar = stops[iVar].Ratio;
            if (endVar < startVar)
                endVar = startVar;

            ColorType c1Var = applyGamma(stops[iVar - 1].Color, gammaDirVar);
            ColorType c2Var = applyGamma(stops[iVar].Color, gammaDirVar);

            unsigned x0Var = startVar;
            unsigned dxVar = endVar - startVar;
            if (gammaArg == 1)
            {
                while (startVar < endVar)
                {
                    cVar = Ramp[startVar] = blendColors(c1Var, c2Var, startVar - x0Var + 1, dxVar);
                    ++startVar;
                }
            }
            else
            {
                while (startVar < endVar)
                {
                    cVar = Ramp[startVar] = blendColors(c1Var, c2Var, startVar - x0Var + 1, dxVar, gammaInvVar);
                    ++startVar;
                }
            }
        }

        for (; endVar < RampSize; endVar++)
        {
            Ramp[endVar] = cVar;
        }
    }
}

// FUNCTION: 0x009CF450
GFxFillStyle::GFxFillStyle(const GFxFillStyle &otherArg)
{
    Type = GFxFill_Solid;

    *this = otherArg;
}

// FUNCTION: 0x009CF480
void GFxFillStyle::Read(GFxLoadProcess *pArg, GFxTagType tagTypeArg)
{
    Type = pArg->ReadU8();
    FillFlags = 0;

    pArg->LogParse("  FillStyle read type = 0x%X\n", Type);

    if (Type == GFxFill_Solid)
    {
        GColor colorVar;
        pArg->ReadRgbaTag(&colorVar, tagTypeArg);

        pArg->LogParse("  color: ");
        pArg->GetStream()->LogParseClass(colorVar);

        if (colorVar.GetAlpha() < 255)
            FillFlags |= FF_HasAlpha;

        RawColor = colorVar.Raw;
    }
    else if (IsGradientFill())
    {
        pArg->GetStream()->ReadMatrix(&ImageMatrix);

        UInt16 numGradientsVar = pArg->ReadU8();

        if (numGradientsVar & 0x10)
            FillFlags |= FF_LinearRGB;

        numGradientsVar &= 0xF;

        GASSERT(numGradientsVar >= 1 && numGradientsVar <= 15);

        pGradientData = new GFxGradientData(static_cast<GFxFillType>(Type), numGradientsVar, IsLinearRGB());
        if (!pGradientData || pGradientData->GetRecordCount() != numGradientsVar)
        {
            if (pGradientData)
                pGradientData->Release();
            RawColor = 0;
            Type = GFxFill_Solid;
            return;
        }

        for (int iVar = 0; iVar < numGradientsVar; iVar++)
        {
            (*pGradientData)[iVar].Read(pArg, tagTypeArg);

            if ((*pGradientData)[iVar].Color.GetAlpha() < 255)
                FillFlags |= FF_HasAlpha;
        }

        pArg->LogParse("  gradients: numGradients = %d\n", numGradientsVar);

        if (Type == GFxFill_FocalPointGradient)
            pGradientData->SetFocalRatio(static_cast<SInt16>(pArg->ReadU16()) / 256.0f);

        GFxResourceId charIdVar = pArg->GetNextGradientId();

        const GFxExporterInfo *exporterInfoVar = pArg->GetExporterInfo();
        bool imageFromFileVar =
            exporterInfoVar && (exporterInfoVar->ExportFlags & GFxExporterInfo::EXF_GradientTexturesExported);

        if (imageFromFileVar)
        {
            GFxResourceHandle rhVar;
            if (pArg->GetResourceHandle(&rhVar, charIdVar))
                pImage.SetFromHandle(rhVar);
        }
        else
        {
            GFxResourceData resDataVar = pGradientData->CreateGradientResourceData();
            GFxResourceHandle rhVar = pArg->AddDataResource(charIdVar, resDataVar);

            if (!rhVar.IsNull())
                pImage.SetFromHandle(rhVar);
        }
    }
    else if (IsImageFill())
    {
        GFxResourceId bitmapResourceIdVar = GFxResourceId(pArg->ReadU16());
        pArg->LogParse("  BitmapChar = %d\n", bitmapResourceIdVar.GetIdIndex());

        pArg->GetResourceHandle(&pImage, bitmapResourceIdVar);

        pArg->GetStream()->ReadMatrix(&ImageMatrix);

        FillFlags |= FF_HasAlpha;
        pArg->GetStream()->LogParseClass(ImageMatrix);
    }
}

// FUNCTION: 0x009CF7F0
void GFxFillStyle::SetLerp(const GFxFillStyle &aArg, const GFxFillStyle &bArg, Float tArg)
{
    GASSERT(tArg >= 0 && tArg <= 1);

    Type = aArg.Type;
    GASSERT(Type == bArg.GetType());

    if (Type == GFxFill_Solid)
    {
        RawColor = GColor::Blend(aArg.GetColor(), bArg.GetColor(), tArg).Raw;
        return;
    }
    else if (IsGradientFill())
    {
        GASSERT(aArg.pGradientData && bArg.pGradientData);
        GASSERT(aArg.pGradientData->GetRecordCount() == bArg.pGradientData->GetRecordCount());

        GFxGradientData &agdVar = *aArg.pGradientData, &bgdVar = *bArg.pGradientData;

        if (pGradientData)
            pGradientData->Release();
        pGradientData = new GFxGradientData(aArg.GetType(), agdVar.GetRecordCount(), aArg.IsLinearRGB());
        if (pGradientData)
        {
            for (UInt jVar = 0; jVar < pGradientData->GetRecordCount(); jVar++)
            {
                (*pGradientData)[jVar].Ratio =
                    static_cast<UByte>(gfrnd(gflerp(agdVar[jVar].Ratio, bgdVar[jVar].Ratio, tArg)));
                (*pGradientData)[jVar].Color = GColor::Blend(agdVar[jVar].Color, bgdVar[jVar].Color, tArg);
            }
        }

        pGradientData->SetFocalRatio(gflerp(agdVar.GetFocalRatio(), bgdVar.GetFocalRatio(), tArg));

        pImage = 0;
    }
    else if (IsImageFill())
    {
        pImage = aArg.pImage;
        GASSERT(pImage == bArg.pImage);
    }

    ImageMatrix.SetLerp(aArg.ImageMatrix, bArg.ImageMatrix, tArg);
}

// FUNCTION: 0x009CFA00 GFxLineStyle::`scalar deleting destructor'

// FUNCTION: 0x009CFA20
GFxLineStyle &GFxLineStyle::operator=(const GFxLineStyle &srcArg)
{
    Width = srcArg.Width;
    Color = srcArg.Color;

#ifndef GFC_NO_FXPLAYER_STROKER
    StyleFlags = srcArg.StyleFlags;
    MiterSize = srcArg.MiterSize;
#endif

    if (pComplexFill)
    {
        delete pComplexFill;
        pComplexFill = 0;
    }
    if (srcArg.pComplexFill)
        pComplexFill = new GFxFillStyle(*srcArg.pComplexFill);

    return *this;
}

// FUNCTION: 0x009CFAA0
void GFxLineStyle::SetComplexFill(const GFxFillStyle &fArg)
{
    if (pComplexFill)
        delete pComplexFill;
    pComplexFill = new GFxFillStyle(fArg);
}

// FUNCTION: 0x009CFAF0
void GFxLineStyle::Read(GFxLoadProcess *load, GFxTagType tagType)
{
    Width = load->ReadU16();

    UInt16 flags = 0;
    if (tagType == GFxTag_DefineShape4)
    {
        flags = load->ReadU16();
        StyleFlags = flags;
        if (flags & LineJoin_Miter)
            MiterSize = load->ReadU16() / 256.0f;
    }

    if (flags & LineFlag_ComplexFill)
    {
        GFxFillStyle fallback;
        pComplexFill = new GFxFillStyle;
        GFxFillStyle *fill = pComplexFill ? pComplexFill : &fallback;
        fill->Read(load, tagType);
        if (fill->IsSolidFill())
            Color = fill->GetColor();
        else if (fill->IsGradientFill())
        {
            GFxGradientData *gradient = fill->GetGradientData();
            if (gradient && gradient->GetRecordCount() > 0)
                Color = (*gradient)[0].Color;
        }
    }
    else
    {
        load->ReadRgbaTag(&Color, tagType);
    }
}

static inline int RadialRampIndex(Float distance, Float radius)
{
    return static_cast<int>(floorf(distance * GFxGradientRamp::RampSize / radius + 0.5f));
}

// FUNCTION: 0x009CFC60
GImage *GFxGradientData::CreateGradientImage(GFxGradientParams *paramsArg) const
{
#ifndef GFC_NO_GRADIENT_GEN
    GASSERT(Type == GFxFill_LinearGradient || Type == GFxFill_RadialGradient || Type == GFxFill_FocalPointGradient);
    GASSERT_ON_GRADIENT_BITMAP_GEN;

    GImage *image = 0;

    UInt column, row, edge;
    int index;
    Float center, radius;
    GColor sample;
    UByte red, green, blue, alpha;
    Float x, y;
    UInt size;

    GFxGradientRamp ramp(pRecords, RecordCount, LinearRGB ? 2.17f : 1.0f);

    switch (Type)
    {
    case GFxFill_LinearGradient:
        if ((image = GImage::Create(GImage::Image_ARGB_8888, GFxGradientRamp::RampSize, 1)) != 0)
        {
            for (column = 0; column < image->Width; column++)
            {
                sample = ramp.GetColor(column);
                image->SetPixelRGBA(column, 0, sample.GetRed(), sample.GetGreen(), sample.GetBlue(), sample.GetAlpha());
            }
        }
        break;

    case GFxFill_RadialGradient:
        size = ComputeRadialGradientImageSize(paramsArg);
        if ((image = GImage::Create(GImage::Image_ARGB_8888, size, size)) != 0)
        {
            center = image->Height / 2.0f;
            radius = center - 1;
            edge = size - 1;

            for (row = 1; row < edge; row++)
            {
                for (column = 1; column < edge; column++)
                {
                    y = row - center + 0.5f;
                    x = column - center + 0.5f;
                    index = RadialRampIndex(sqrtf(x * x + y * y), radius);
                    if (index > GFxGradientRamp::RampSize - 1)
                    {
                        index = GFxGradientRamp::RampSize - 1;
                    }
                    sample = ramp.GetColor(index);
                    image->SetPixelRGBA(column, row, sample.GetRed(), sample.GetGreen(), sample.GetBlue(),
                                        sample.GetAlpha());
                }
            }
            sample = ramp.GetColor(GFxGradientRamp::RampSize - 1);
            red = sample.GetRed();
            green = sample.GetGreen();
            blue = sample.GetBlue();
            alpha = sample.GetAlpha();
            for (column = 1; column < size; column++)
            {
                image->SetPixelRGBA(column, 0, red, green, blue, alpha);
                image->SetPixelRGBA(image->Width - 1, column, red, green, blue, alpha);
                image->SetPixelRGBA(image->Width - column - 1, image->Height - 1, red, green, blue, alpha);
                image->SetPixelRGBA(0, image->Height - column - 1, red, green, blue, alpha);
            }
        }
        break;

    case GFxFill_FocalPointGradient:
        size = ComputeRadialGradientImageSize(paramsArg);
        if ((image = GImage::Create(GImage::Image_ARGB_8888, size, size)) != 0)
        {
            center = image->Height / 2.0f;
            radius = center - 1;
            edge = size - 1;

            GFocalRadialGradient focal(radius, FocalRatio * radius, 0);

            for (row = 1; row < edge; row++)
            {
                for (column = 1; column < edge; column++)
                {
                    y = row - center + 0.5f;
                    x = column - center + 0.5f;
                    index = RadialRampIndex(focal.Calculate(x, y), radius);
                    if (index > GFxGradientRamp::RampSize - 1)
                    {
                        index = GFxGradientRamp::RampSize - 1;
                    }
                    sample = ramp.GetColor(index);
                    image->SetPixelRGBA(column, row, sample.GetRed(), sample.GetGreen(), sample.GetBlue(),
                                        sample.GetAlpha());
                }
            }
            sample = ramp.GetColor(GFxGradientRamp::RampSize - 1);
            red = sample.GetRed();
            green = sample.GetGreen();
            blue = sample.GetBlue();
            alpha = sample.GetAlpha();
            for (column = 1; column < size; column++)
            {
                image->SetPixelRGBA(column, 0, red, green, blue, alpha);
                image->SetPixelRGBA(image->Width - 1, column, red, green, blue, alpha);
                image->SetPixelRGBA(image->Width - column - 1, image->Height - 1, red, green, blue, alpha);
                image->SetPixelRGBA(0, image->Height - column - 1, red, green, blue, alpha);
            }
        }
        break;
    }
    return image;
#else
    return 0;
#endif
}

// FUNCTION: 0x009D0170
GFxLineStyle::GFxLineStyle(const GFxLineStyle &other)
{
    pComplexFill = 0;
    *this = other;
}

// The exe shares these two with the other key interfaces' (0x009CED30, 0x0095EB50).
void GFxGradientImageResourceKey::AddRef(GFxResourceKey::KeyHandle hdata)
{
    GradientFromKey(hdata)->AddRef();
}

void GFxGradientImageResourceKey::Release(GFxResourceKey::KeyHandle hdata)
{
    GradientFromKey(hdata)->Release();
}

// FUNCTION: 0x009D0190
GFxImageResource *GFxGradientData::CreateImageResource(GFxResourceWeakLib *lib, GFxGradientParams *params,
                                                       GFxImageCreator *imageCreator, GFxRenderConfig *renderConfig,
                                                       GFxLog *log, bool threadedLoading)
{
    GFxResourceKey gradientKey = CreateGradientKey();
    GFxImageResource *resource = 0;
    GFxResourceLib::BindHandle binding;
    if (lib->BindResourceKey(&binding, gradientKey) == GFxResourceLib::RS_NeedsResolve)
    {
        GPtr<GImage> image(CreateGradientImage(params), GPtr<GImage>::Adopt);
        if (image)
        {
            GFxImageCreateInfo createInfo(image, GFxResource::Use_Gradient, renderConfig, log);
            createInfo.ThreadedLoading = threadedLoading;
            GPtr<GImageInfoBase> imageInfo;
            if (imageCreator)
                imageInfo.AdoptPtr(imageCreator->CreateImage(createInfo));
            resource = new GFxImageResource(imageInfo, gradientKey, GFxResource::Use_Gradient);
            if (resource)
                binding.ResolveResource(resource);
        }
        if (!resource)
            binding.CancelResolve("Failed to create gradient");
    }
    else
    {
        resource = static_cast<GFxImageResource *>(binding.WaitForResolve());
    }
    return resource;
}

// FUNCTION: 0x009D02F0
bool GFxGradientImageResourceCreator::CreateResource(DataHandle hdata, GFxResourceBindData *bindData,
                                                     GFxLoadStates *loadContext) const
{
    GFxGradientData *gradient = static_cast<GFxGradientData *>(hdata);
    GFxImageResource *result = gradient->CreateImageResource(
        loadContext->GetLib(), loadContext->pBindStates->pGradientParams, loadContext->pBindStates->pImageCreator,
        loadContext->GetRenderConfig(), loadContext->GetLog(), loadContext->IsThreadedLoading());
    // Replace the old binding with the owned result, which may be null.
    bindData->pResource.AdoptPtr(result);
    return result != 0;
}

// FUNCTION: 0x009D0350
bool GFxFillStyle::GetFillTexture(GRenderer::FillTexture *ftextureArg, const GFxDisplayContext &dcArg,
                                  Float scaleMultiplierArg, const GRenderer::Matrix *s9gImgAdjustArg) const
{
    GRenderer *rendererVar = dcArg.GetRenderer();
    GRenderer::Matrix imgMtxVar;
    GASSERT(rendererVar);
    GASSERT(dcArg.pResourceBinding);

    if (IsGradientFill())
    {
        GFxImageResource *imageResVar = (*dcArg.pResourceBinding)[pImage];
        GASSERT(!imageResVar || (imageResVar->GetResourceType() == GFxResource::RT_Image));

        if (!imageResVar)
        {
            if (pImage.IsIndex())
            {
                GASSERT(0);
                return 0;
            }

            imageResVar = pGradientData->CreateImageResource(dcArg.pWeakLib, dcArg.pGradientParams, dcArg.pImageCreator,
                                                             dcArg.GetRenderConfig(), dcArg.pLog, false);

            if (imageResVar)
            {
                pImage = imageResVar;

                imageResVar->Release();
            }
        }

        if (imageResVar)
        {
            GImageInfoBase *imageInfoVar = imageResVar->GetImageInfo();

            if (imageInfoVar)
            {
                ftextureArg->pTexture = imageInfoVar->GetTexture(rendererVar);
                ftextureArg->WrapMode = GRenderer::Wrap_Clamp;
                ftextureArg->SampleMode = GRenderer::Sample_Linear;

                ftextureArg->TextureMatrix.SetIdentity();

                if (Type == GFxFill_LinearGradient)
                {
                    ftextureArg->TextureMatrix.AppendScaling(1.0f / 128.0f);
                    ftextureArg->TextureMatrix.AppendTranslation(128.F, 0.F);
                }
                else
                {
                    UInt radialGradientImageSizeVar = imageInfoVar->GetWidth();
                    Float halfSizeVar = radialGradientImageSizeVar / 2.0f;

                    ftextureArg->TextureMatrix.AppendScaling(1.0f / (32768 / (radialGradientImageSizeVar - 2)));
                    ftextureArg->TextureMatrix.AppendTranslation(halfSizeVar, halfSizeVar);
                }

                imgMtxVar = ImageMatrix;
                if (s9gImgAdjustArg)
                    imgMtxVar.Append(*s9gImgAdjustArg);

                ftextureArg->TextureMatrix.Prepend(imgMtxVar.GetInverse());
                ftextureArg->TextureMatrix.PrependScaling(scaleMultiplierArg);

                return 1;
            }
        }
    }
    else if (IsImageFill())
    {
        GFxImageResource *imageResVar = (*dcArg.pResourceBinding)[pImage];
        GImageInfoBase *imageInfoVar = imageResVar ? imageResVar->GetImageInfo() : 0;

        if (imageInfoVar)
        {
            GTexture *textureVar = imageInfoVar->GetTexture(rendererVar);
            if (textureVar)
            {
                GRenderer::BitmapWrapMode wmVar = GRenderer::Wrap_Repeat;
                GRenderer::BitmapSampleMode smVar = GRenderer::Sample_Linear;

                switch (Type)
                {
                case GFxFill_TiledSmoothImage:
                    wmVar = GRenderer::Wrap_Repeat;
                    smVar = GRenderer::Sample_Linear;
                    break;
                case GFxFill_ClippedSmoothImage:
                    wmVar = GRenderer::Wrap_Clamp;
                    smVar = GRenderer::Sample_Linear;
                    break;
                case GFxFill_TiledImage:
                    wmVar = GRenderer::Wrap_Repeat;
                    smVar = GRenderer::Sample_Point;
                    break;
                case GFxFill_ClippedImage:
                    wmVar = GRenderer::Wrap_Clamp;
                    smVar = GRenderer::Sample_Point;
                    break;
                }

                imgMtxVar = ImageMatrix;
                if (s9gImgAdjustArg)
                    imgMtxVar.Append(*s9gImgAdjustArg);

                ftextureArg->pTexture = textureVar;
                ftextureArg->TextureMatrix.SetInverse(imgMtxVar);
                ftextureArg->TextureMatrix.PrependScaling(scaleMultiplierArg);
                ftextureArg->WrapMode = wmVar;
                ftextureArg->SampleMode = smVar;
                return 1;
            }
        }
    }

    return 0;
}

// FUNCTION: 0x009D06B0 GFxFillStyle::Apply
void GFxFillStyle::Apply(const GFxDisplayContext &dcArg, Float scaleMultiplierArg,
                         const GRenderer::Matrix *s9gImgAdjustArg) const
{
    GRenderer *rendererVar = dcArg.GetRenderer();

    if (Type == GFxFill_Solid)
    {
        rendererVar->FillStyleColor(GColor(RawColor));
    }
    else
    {
        GRenderer::FillTexture ftVar;
        ftVar.pTexture = 0;

        GetFillTexture(&ftVar, dcArg, scaleMultiplierArg, s9gImgAdjustArg);
        if (ftVar.pTexture)
            rendererVar->FillStyleBitmap(&ftVar);
    }
}
