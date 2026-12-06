// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GFxGradientImageResourceKey.h"
#include "GFxGradientImageResourceCreator.h"
#include "gfx/GRenderer.h"
#include "gfx/GImage.h"
#include "gfx/GFxStyles.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxFontResource.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxGradientRamp.h"
#include "GFxGradientData.h"
#include "GFxImageResource.h"
#include "GFxResourceLib.h"
#include "GFxImageCreator.h"
#include "gfx/GFxMesh.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxScale9Grid.h"
#include "GFxLineStyle.h"
#include "gfx/GRefCount.h"
// === FROM GFxStyles.cpp ===
#ifdef GFC_ASSERT_ON_GRADIENT_BITMAP_GEN
#define GASSERT_ON_GRADIENT_BITMAP_GEN GASSERT(0)
#else
#define GASSERT_ON_GRADIENT_BITMAP_GEN ((void)0)
#endif

// FUNCTION: 0x0097AE20 GFxGradientImageResourceKey::`scalar deleting destructor'
// FUNCTION: 0x00AD9220 `dynamic atexit destructor for 'g_GFxGradientImageResourceKey''
GFxGradientImageResourceKey g_GFxGradientImageResourceKey;

GFxGradientImageResourceCreator g_gfxGradientImageResourceCreator; // the gradient images' creator

GFxGradientRecord::GFxGradientRecord() : Ratio(0)
{
}

GFxFillStyle::GFxFillStyle(const GFxFillStyle &otherArg)
{
    Type = GFxFill_Solid;

    *this = otherArg;
}

// The gradient key interface object (0x00C1B7B0). Its class has the implicit
// destructor, so the compiler makes its deleting destructor (with the vftable)
// and the atexit destructor of this object.

// FUNCTION: 0x009CE190 GFxLoadProcess::ReadU16

GFxResourceKey GFxGradientData::CreateGradientKey()
{
    return GFxResourceKey(&g_GFxGradientImageResourceKey, this);
}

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
    UInt iVar;
    size_t hashCodeVar = Type;
    for (iVar = 0; iVar < RecordCount; iVar++)
        hashCodeVar ^= pRecords[iVar].GetHashCode();
    return hashCodeVar;
}

// === FROM GFxGradientData.cpp ===

// From src/ThirdParty_Scaleform/0x009CE290_FUN_009CE290.cpp
// FUNCTION: 0x009CE290
GFxResourceData GFxGradientData::CreateGradientResourceData()
{
    return GFxResourceData(reinterpret_cast<GFxResourceData::DataInterface *>(&g_gfxGradientImageResourceCreator),
                           this);
}

// FUNCTION: 0x009CE2C0 GFxGradientData::CreateGradientKey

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
    return (UByte)floor(pow(vArg / 65535.0f, gammaArg) * 255.0f + 0.5f);
}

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

                GFxFillStyle *thisNonConstVar = const_cast<GFxFillStyle *>(this);
                thisNonConstVar->pImage = imageResVar;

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
                    Float halfSizeVar = Float(radialGradientImageSizeVar) / 2;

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

// FUNCTION: 0x009CE4D0
UInt GFxGradientData::ComputeRadialGradientImageSize(GFxGradientParams *paramsArg) const
{
    UInt radialGradientImageSizeVar = 0;

    if (paramsArg && !paramsArg->IsAdaptive())
    {
        radialGradientImageSizeVar =
            paramsArg->GetRadialImageSize() ? paramsArg->GetRadialImageSize() : GFX_GRADIENT_SIZE_DEFAULT;
    }

#ifdef GFX_ADAPTIVE_GRADIENT_SIZE
    if (radialGradientImageSizeVar == 0)
    {

        UInt iVar;
        Float maxSlopeVar = 0;
        for (iVar = 1; iVar < GetRecordCount(); ++iVar)
        {
            Float slopeVar;
            const GFxGradientRecord &g1Var = pRecords[iVar - 1];
            const GFxGradientRecord &g2Var = pRecords[iVar];
            Float dxVar = (Float)g2Var.Ratio - (Float)g1Var.Ratio;
            if (dxVar > 0)
            {
                slopeVar = abs((int)g1Var.Color.GetRed() - (int)g2Var.Color.GetRed()) / dxVar;
                if (slopeVar > maxSlopeVar)
                    maxSlopeVar = slopeVar;
                slopeVar = abs((int)g1Var.Color.GetGreen() - (int)g2Var.Color.GetGreen()) / dxVar;
                if (slopeVar > maxSlopeVar)
                    maxSlopeVar = slopeVar;
                slopeVar = abs((int)g1Var.Color.GetBlue() - (int)g2Var.Color.GetBlue()) / dxVar;
                if (slopeVar > maxSlopeVar)
                    maxSlopeVar = slopeVar;
                slopeVar = abs((int)g1Var.Color.GetAlpha() - (int)g2Var.Color.GetAlpha()) / dxVar;
                if (slopeVar > maxSlopeVar)
                    maxSlopeVar = slopeVar;
            }
        }

        if (maxSlopeVar == 0)
            return GFX_GRADIENT_SIZE_DEFAULT;

        if (LinearRGB)
            maxSlopeVar *= 1.5f;

        if (Type == GFxFill_FocalPointGradient)
        {
            Float rVar = fabsf(FocalRatio);
            if (rVar > 0.5f)
                maxSlopeVar /= 1.01f - rVar;
        }

        if (maxSlopeVar < 0)
            maxSlopeVar = 0;

        maxSlopeVar = sqrtf((maxSlopeVar + 0.18f) * 5);
        UInt idxVar = (UInt)maxSlopeVar;
        if (idxVar >= sizeof(GFxGradientData_RadialGradientSizeTable) / sizeof(UInt))
            idxVar = sizeof(GFxGradientData_RadialGradientSizeTable) / sizeof(UInt) - 1;
        return GFxGradientData_RadialGradientSizeTable[idxVar];
    }
    else
        return radialGradientImageSizeVar;
#else
    return radialGradientImageSizeVar ? radialGradientImageSizeVar : GFX_GRADIENT_SIZE_DEFAULT;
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
    Type = (UByte)typeArg;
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
        return 1;

    GFxGradientRecord *newRecordsVar = 0;
    if (countArg)
        if ((newRecordsVar = (GFxGradientRecord *)GALLOC(sizeof(GFxGradientRecord) * countArg)) == 0)
            return 0;

    if (pRecords)
    {
        UInt copyCountVar = GTL::gmin(countArg, RecordCount);
        for (UInt iVar = 0; iVar < copyCountVar; iVar++)
            newRecordsVar[iVar] = pRecords[iVar];
        GFREE(pRecords);
    }

    pRecords = newRecordsVar;
    RecordCount = countArg;
    return 1;
}

// FUNCTION: 0x009CECB0
bool GFxGradientData::operator==(const GFxGradientData &otherArg) const
{
    if ((RecordCount != otherArg.RecordCount) || (Type != otherArg.Type) || (FocalRatio != otherArg.FocalRatio) ||
        (LinearRGB != otherArg.LinearRGB))
        return 0;

    UInt iVar;
    for (iVar = 0; iVar < RecordCount; iVar++)
        if (pRecords[iVar] != otherArg.pRecords[iVar])
            return 0;
    return 1;
}

void GFxLineStyle::SetComplexFill(const GFxFillStyle &fArg)
{
    if (pComplexFill)
        delete pComplexFill;
    pComplexFill = new GFxFillStyle(fArg);
}

GFxFillStyle *GFxLineStyle::CreateComplexFill()
{
    if (pComplexFill == 0)
        pComplexFill = new GFxFillStyle;
    return pComplexFill;
}

// From src/ThirdParty_Scaleform/0x009CED40_FUN_009CED40.cpp
// FUNCTION: 0x009CED40
GFxResourceKey::KeyType GFxGradientImageResourceKey::GetKeyType(GFxResourceKey::KeyHandle) const
{
    return GFxResourceKey::Key_Gradient;
}

// From src/ThirdParty_Scaleform/0x009CED50_FUN_009CED50.cpp
// FUNCTION: 0x009CED50
size_t GFxGradientImageResourceKey::GetHashCode(GFxResourceKey::KeyHandle hdata) const
{
    return ((GFxGradientData *)hdata)->GetHashCode();
}

// From src/ThirdParty_Scaleform/0x009CED60_FUN_009CED60.cpp
// FUNCTION: 0x009CED60
bool GFxGradientImageResourceKey::KeyEquals(GFxResourceKey::KeyHandle hdata, const GFxResourceKey &other)
{
    if (this != other.GetKeyInterface())
        return false;
    return *((GFxGradientData *)hdata) == *((GFxGradientData *)other.GetKeyData());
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

// FUNCTION: 0x009CEF90 GFxLineStyle::CreateComplexFill

// FUNCTION: 0x009CEFC0
void GFxLineStyle::Apply(GRenderer *prenderer) const
{
    prenderer->LineStyleColor(Color);
}

// FUNCTION: 0x009CEFE0
GFxGradientData::GFxGradientData(GFxFillType type, UInt16 recordCount, bool linearRgb)
{
    SetRefCountMode(1);
    Type = (UByte)type;
    pRecords = 0;
    RecordCount = 0;
    SetRecordCount(recordCount);
    FocalRatio = 0.0f;
    LinearRGB = linearRgb;
}

// FUNCTION: 0x009CF030
GColor GFxGradientRamp::blendColors(const ColorType &c1Arg, const ColorType &c2Arg, int ratioArg, int maxRatioArg,
                                    Float gammaArg)
{
    int alphaDivVar = (maxRatioArg << 8) | maxRatioArg;
    return GColor(applyGamma(UInt16(c1Arg.r + int(c2Arg.r - c1Arg.r) * ratioArg / maxRatioArg), gammaArg),
                  applyGamma(UInt16(c1Arg.g + int(c2Arg.g - c1Arg.g) * ratioArg / maxRatioArg), gammaArg),
                  applyGamma(UInt16(c1Arg.b + int(c2Arg.b - c1Arg.b) * ratioArg / maxRatioArg), gammaArg),
                  UByte(c1Arg.a + int(c2Arg.a - c1Arg.a) * ratioArg / alphaDivVar));
}

// === FROM GFxFillStyle.cpp ===

// FUNCTION: 0x009CF0F0
void GFxGradientRamp::Init(const GFxGradientRecord *colorStopsArg, unsigned numColorsArg, Float gammaArg)
{
    unsigned iVar;
    if (numColorsArg == 0 || colorStopsArg == 0)
    {
        GFxGradientRecord fakeColorVar;
        fakeColorVar.Ratio = 0;
        fakeColorVar.Color = 0xFF000000;
        numColorsArg = 1;
        colorStopsArg = &fakeColorVar;
    }

    if (numColorsArg > 1)
    {
        UInt16 gammaDirVar[256];
        Float gammaInvVar = 1;

        if (gammaArg == 1)
        {
            for (iVar = 0; iVar < 256; iVar++)
            {
                gammaDirVar[iVar] = UInt16((iVar << 8) | iVar);
            }
        }
        else
        {

            for (iVar = 0; iVar < 256; iVar++)
            {
                gammaDirVar[iVar] = (UInt16)floor(pow(iVar / 255.0f, gammaArg) * 65535.0f + 0.5f);
            }
            gammaInvVar = 1 / gammaArg;
        }

        unsigned startVar = colorStopsArg[0].Ratio;
        unsigned endVar = 0;
        GColor cVar = colorStopsArg[0].Color;
        for (iVar = 0; iVar < startVar; iVar++)
        {
            Ramp[iVar] = cVar;
        }
        for (iVar = 1; iVar < numColorsArg; iVar++)
        {
            endVar = colorStopsArg[iVar].Ratio;
            if (endVar < startVar)
                endVar = startVar;

            ColorType c1Var = applyGamma(colorStopsArg[iVar - 1].Color, gammaDirVar);
            ColorType c2Var = applyGamma(colorStopsArg[iVar].Color, gammaDirVar);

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
    else
    {
        for (iVar = 0; iVar < RampSize; iVar++)
        {
            Ramp[iVar] = colorStopsArg[0].Color;
        }
    }
}

// FUNCTION: 0x009CF450 GFxFillStyle::GFxFillStyle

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

        pGradientData = new GFxGradientData((GFxFillType)Type, numGradientsVar, IsLinearRGB());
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

        if (!pArg->GetResourceHandle(&pImage, bitmapResourceIdVar))
        {
        }

        pArg->GetStream()->ReadMatrix(&ImageMatrix);

        FillFlags |= FF_HasAlpha;
        pArg->GetStream()->LogParseClass(ImageMatrix);
    }
}

// === FROM GFxLineStyle.cpp ===

// FUNCTION: 0x009CF7F0
void GFxFillStyle::SetLerp(const GFxFillStyle &aArg, const GFxFillStyle &bArg, Float tArg)
{
    GASSERT(tArg >= 0 && tArg <= 1);

    Type = (UByte)aArg.GetType();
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
                (*pGradientData)[jVar].Ratio = (UByte)gfrnd(gflerp(agdVar[jVar].Ratio, bgdVar[jVar].Ratio, tArg));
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

// FUNCTION: 0x009CFAA0 GFxLineStyle::SetComplexFill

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
            MiterSize = static_cast<Float>(load->ReadU16()) / 256.0f;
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

// FUNCTION: 0x009CFC60
GImage *GFxGradientData::CreateGradientImage(GFxGradientParams *paramsArg) const
{
#ifndef GFC_NO_GRADIENT_GEN
    GASSERT(Type == GFxFill_LinearGradient || Type == GFxFill_RadialGradient || Type == GFxFill_FocalPointGradient);
    GASSERT_ON_GRADIENT_BITMAP_GEN;

    GImage *imVar = 0;

    UInt iVar, jVar, sizeVar;
    int ratioVar;
    Float centerVar, radiusVar;
    GColor sampleVar;
    UByte rVar, gVar, bVar, aVar;
    Float xVar, yVar;
    UInt imgSizeVar;

    GFxGradientRamp rampVar(pRecords, RecordCount, LinearRGB ? 2.17f : 1.0f);

    switch (Type)
    {
    case GFxFill_LinearGradient:
        if ((imVar = GImage::Create(GImage::Image_ARGB_8888, 256, 1)) != 0)
        {
            for (iVar = 0; iVar < imVar->Width; iVar++)
            {
                sampleVar = rampVar.GetColor(iVar);
                imVar->SetPixelRGBA(iVar, 0, sampleVar.GetRed(), sampleVar.GetGreen(), sampleVar.GetBlue(),
                                    sampleVar.GetAlpha());
            }
        }
        break;

    case GFxFill_RadialGradient:
        imgSizeVar = ComputeRadialGradientImageSize(paramsArg);
        if ((imVar = GImage::Create(GImage::Image_ARGB_8888, imgSizeVar, imgSizeVar)) != 0)
        {
            centerVar = imVar->Height / 2.0f;
            radiusVar = centerVar - 1;
            sizeVar = imgSizeVar - 1;

            for (jVar = 1; jVar < sizeVar; jVar++)
            {
                for (iVar = 1; iVar < sizeVar; iVar++)
                {
                    yVar = jVar - centerVar + 0.5f;
                    xVar = iVar - centerVar + 0.5f;
                    ratioVar = (int)floorf((float)sqrt(xVar * xVar + yVar * yVar) * 256 / radiusVar + 0.5f);
                    if (ratioVar > 255)
                    {
                        ratioVar = 255;
                    }
                    sampleVar = rampVar.GetColor(ratioVar);
                    imVar->SetPixelRGBA(iVar, jVar, sampleVar.GetRed(), sampleVar.GetGreen(), sampleVar.GetBlue(),
                                        sampleVar.GetAlpha());
                }
            }
            sampleVar = rampVar.GetColor(255);
            rVar = sampleVar.GetRed();
            gVar = sampleVar.GetGreen();
            bVar = sampleVar.GetBlue();
            aVar = sampleVar.GetAlpha();
            for (iVar = 1; iVar < imgSizeVar; iVar++)
            {
                imVar->SetPixelRGBA(iVar, 0, rVar, gVar, bVar, aVar);
                imVar->SetPixelRGBA(imVar->Width - 1, iVar, rVar, gVar, bVar, aVar);
                imVar->SetPixelRGBA(imVar->Width - iVar - 1, imVar->Height - 1, rVar, gVar, bVar, aVar);
                imVar->SetPixelRGBA(0, imVar->Height - iVar - 1, rVar, gVar, bVar, aVar);
            }
        }
        break;

    case GFxFill_FocalPointGradient:
        imgSizeVar = ComputeRadialGradientImageSize(paramsArg);
        if ((imVar = GImage::Create(GImage::Image_ARGB_8888, imgSizeVar, imgSizeVar)) != 0)
        {
            centerVar = imVar->Height / 2.0f;
            radiusVar = centerVar - 1;
            sizeVar = imgSizeVar - 1;

            GFocalRadialGradient grVar(radiusVar, FocalRatio * radiusVar, 0);

            for (jVar = 1; jVar < sizeVar; jVar++)
            {
                for (iVar = 1; iVar < sizeVar; iVar++)
                {
                    yVar = jVar - centerVar + 0.5f;
                    xVar = iVar - centerVar + 0.5f;
                    ratioVar = (int)floorf(grVar.Calculate(xVar, yVar) * 256 / radiusVar + 0.5f);
                    if (ratioVar > 255)
                    {
                        ratioVar = 255;
                    }
                    sampleVar = rampVar.GetColor(ratioVar);
                    imVar->SetPixelRGBA(iVar, jVar, sampleVar.GetRed(), sampleVar.GetGreen(), sampleVar.GetBlue(),
                                        sampleVar.GetAlpha());
                }
            }
            sampleVar = rampVar.GetColor(255);
            rVar = sampleVar.GetRed();
            gVar = sampleVar.GetGreen();
            bVar = sampleVar.GetBlue();
            aVar = sampleVar.GetAlpha();
            for (iVar = 1; iVar < imgSizeVar; iVar++)
            {
                imVar->SetPixelRGBA(iVar, 0, rVar, gVar, bVar, aVar);
                imVar->SetPixelRGBA(imVar->Width - 1, iVar, rVar, gVar, bVar, aVar);
                imVar->SetPixelRGBA(imVar->Width - iVar - 1, imVar->Height - 1, rVar, gVar, bVar, aVar);
                imVar->SetPixelRGBA(0, imVar->Height - iVar - 1, rVar, gVar, bVar, aVar);
            }
        }
        break;
    }
    return imVar;
#else
    return 0;
#endif
}

// === FROM GFxGradientImageResourceKey.cpp ===

// FUNCTION: 0x009D0170
GFxLineStyle::GFxLineStyle(const GFxLineStyle &other)
{
    pComplexFill = 0;
    *this = other;
}

// The exe shares these two with the other key interfaces' (0x009CED30, 0x0095EB50).
void GFxGradientImageResourceKey::AddRef(GFxResourceKey::KeyHandle hdata)
{
    ((GRefCountBaseImpl *)hdata)->AddRef();
}

void GFxGradientImageResourceKey::Release(GFxResourceKey::KeyHandle hdata)
{
    ((GRefCountBaseImpl *)hdata)->Release();
}

// From src/ThirdParty_Scaleform/0x009D0190_FUN_009D0190.cpp
// FUNCTION: 0x009D0190
GFxImageResource *GFxGradientData::CreateImageResource(GFxResourceWeakLib *libArg, GFxGradientParams *paramsArg,
                                                       GFxImageCreator *imageCreatorArg, GFxRenderConfig *rconfigArg,
                                                       GFxLog *logArg, bool threadedLoadingArg)
{
    GFxResourceKey gradientKeyVar = CreateGradientKey();
    GFxImageResource *resVar = 0;
    GFxResourceLib::BindHandle bhVar;
    if (libArg->BindResourceKey(&bhVar, gradientKeyVar) == GFxResourceLib::RS_NeedsResolve)
    {
        GPtr<GImage> imageVar = *CreateGradientImage(paramsArg);
        if (imageVar)
        {
            GFxImageCreateInfo icreateInfoVar(imageVar, GFxResource::Use_Gradient, rconfigArg, logArg);
            icreateInfoVar.ThreadedLoading = threadedLoadingArg;
            GPtr<GImageInfoBase> imageInfoVar;
            if (imageCreatorArg)
                imageInfoVar =
                    *(GImageInfoBase *)imageCreatorArg->CreateImage(*(GUI::ImageCreateInfo *)&icreateInfoVar);
            resVar = new GFxImageResource(imageInfoVar, gradientKeyVar, GFxResource::Use_Gradient);
            if (resVar)
                bhVar.ResolveResource(resVar);
        }
        if (!resVar)
            bhVar.CancelResolve("Failed to create gradient");
    }
    else
    {
        resVar = (GFxImageResource *)bhVar.WaitForResolve();
    }
    return resVar;
}

// FUNCTION: 0x009D02F0
bool GFxGradientImageResourceCreator::CreateResource(DataHandle param1, GFxResourceBindData *param2,
                                                     GFxLoadStates *loadContext) const
{
    GFxImageResource *result =
        ((GFxGradientData *)param1)
            ->CreateImageResource(loadContext->GetLib(), loadContext->pBindStates->pGradientParams,
                                  loadContext->pBindStates->pImageCreator, loadContext->GetRenderConfig(),
                                  loadContext->GetLog(), loadContext->IsThreadedLoading());
    param2->pResource = *result;
    return result != 0;
}

// FUNCTION: 0x00AD9210 `dynamic atexit destructor for 'g_gfxGradientImageResourceCreator''

// FUNCTION: 0x009D0350 GFxFillStyle::GetFillTexture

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

// FUNCTION: 0x009CED30 GFxResourceData::DataInterface::AddRef
