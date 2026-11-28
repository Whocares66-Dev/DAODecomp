// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxTagLoaders.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxFontResource.h"
#include "gfx/GContainers.h"
#include "gfx/GStd.h"
#include "gfx/GUTF8Util.h"
#include "gfx/GRenderer.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxFontCacheManager.h"
#include "gfx/GFxTextLineBuffer.h"
#include "gfx/GFxShapeCharacterDef.h"

struct GFxCharRange
{
    UInt16 Start;
    UInt16 End;
    GFxCharRange()
    {
    }
    GFxCharRange(UInt16 s, UInt16 e) : Start(s), End(e)
    {
    }
};

struct GFxCharRangeLess
{
    bool operator()(const GFxCharRange &a, const GFxCharRange &b) const
    {
        return a.Start < b.Start;
    }
};

// Formats sorted character code ranges into a comma-separated hex string
// (truncated after 5 ranges).

// From src/ThirdParty_Scaleform/0x00910350_GFx_CreateImageFileResource.cpp
// FUNCTION: 0x00910350
static GFxResourceHandle GFx_CreateImageFileResource(GFxLoadProcess *p, GFxResourceId rid, const char *pimageFileName,
                                                     const char *pimageExportName, UInt16 bitmapFormat,
                                                     UInt16 targetWidth, UInt16 targetHeight)
{
    GFxResourceHandle hres;
    GPtr<GFxImageFileInfo> pimageFileInfo = *new GFxImageFileInfo;
    if (pimageFileInfo)
    {
        pimageFileInfo->FileName = pimageFileName;
        pimageFileInfo->ExportName = pimageExportName;
        pimageFileInfo->pExporterInfo = p->GetExporterInfo();
        pimageFileInfo->Format = (GFxFileConstants::FileFormatType)bitmapFormat;
        pimageFileInfo->TargetWidth = targetWidth;
        pimageFileInfo->TargetHeight = targetHeight;

        if (rid.GetIdType() == GFxResourceId::IdType_FontImage)
            pimageFileInfo->Use = GFxResource::Use_FontTexture;

        hres = p->AddDataResource(rid, GFxImageFileResourceCreator::CreateImageFileResourceData(pimageFileInfo));
    }
    return hres;
}

void GSTDCALL GFx_DefineExternalGradientImageLoader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    GFxStream *in = p->GetStream();
    UInt16 gradientId = in->ReadU16();
    GFxResourceId rid(gradientId | GFxResourceId::IdType_GradientImage);
    UInt16 bitmapFormat = in->ReadU16();
    UInt16 gradSize = in->ReadU16();
    char *pimageFileName = in->ReadStringWithLength();
    in->LogParse("  DefineExternalGradientImage: tagInfo.TagType = %d, id = "
                 "0x%X, fmt = %d, name = '%s', size = %d\n",
                 tagInfo.TagType, rid.GetIdValue(), bitmapFormat, pimageFileName, gradSize);
    GFx_CreateImageFileResource(p, rid, pimageFileName, "", bitmapFormat, gradSize, gradSize);
    if (pimageFileName)
        GFREE(pimageFileName);
}

// From src/ThirdParty_Scaleform/0x009494E0_GFx_ReadFillStyles.cpp
// FUNCTION: 0x009494E0
static int GFx_ReadFillStyles(GTL::garray<GFxFillStyle> *stylesArg, GFxLoadProcess *pArg, GFxTagType tagTypeArg)
{
    UInt fillStyleCountVar = pArg->ReadU8();
    if (tagTypeArg > GFxTag_DefineShape)
    {
        if (fillStyleCountVar == 0xFF)
            fillStyleCountVar = pArg->ReadU16();
    }
    int offVar = pArg->Tell();

    if (stylesArg)
    {
        pArg->LogParse("  GFx_ReadFillStyles: count = %d\n", fillStyleCountVar);

        UInt baseIndexVar = (UInt)stylesArg->size();
        if (fillStyleCountVar)
            stylesArg->resize(baseIndexVar + fillStyleCountVar);
        for (UInt iVar = 0; iVar < fillStyleCountVar; iVar++)
        {
            pArg->AlignStream();
            (*stylesArg)[baseIndexVar + iVar].Read(pArg, tagTypeArg);
        }
    }
    else if (fillStyleCountVar > 0)
    {
        pArg->LogError("Error: GFx_ReadFillStyles, trying to read %d fillstyles "
                       "into no-style shape\n",
                       fillStyleCountVar);
    }
    return offVar;
}

int CallReadFillStyles1(GTL::garray<GFxFillStyle> *s, GFxLoadProcess *p, GFxTagType t)
{
    return GFx_ReadFillStyles(s, p, t);
}

int CallReadFillStyles2(GTL::garray<GFxFillStyle> *s, GFxLoadProcess *p, GFxTagType t)
{
    return GFx_ReadFillStyles(s, p, t);
}

// From src/ThirdParty_Scaleform/0x0095E650_GFx_FormatCharRanges.cpp
// FUNCTION: 0x0095E650
static GFxString GFx_FormatCharRanges(const GTL::garray<GFxCharRange> &ranges)
{
    GFxString str;
    char buf[512];
    int count = 0;
    UInt16 start = 0;
    UInt i = 0;
    bool closed = true;
    for (; i < ranges.size(); ++i)
    {
        if (i == 0)
        {
            start = ranges[0].Start;
            closed = false;
        }
        else
        {
            UInt16 prevEnd = ranges[i - 1].End;
            if ((int)ranges[i].Start > (int)prevEnd + 1)
            {
                if (start == prevEnd)
                    gfc_sprintf(buf, sizeof(buf), "0x%x", start);
                else
                    gfc_sprintf(buf, sizeof(buf), "0x%x-0x%x", start, prevEnd);
                if (count != 0)
                    str += ", ";
                str += buf;
                ++count;
                closed = true;
                if (count > 4)
                    break;
                start = ranges[i].Start;
                closed = false;
            }
        }
    }
    if (!closed)
    {
        gfc_sprintf(buf, sizeof(buf), "0x%x-0x%x", start, ranges[ranges.size() - 1].End);
        if (count != 0)
            str += ", ";
        str += buf;
    }
    if (i < ranges.size())
        str += " (truncated)";
    return str;
}

GFxString GFxFontData::GetCharRanges() const
{
    UInt16 last = 0;
    GTL::garray<GFxCharRange> ranges;
    GTL::ghash_identity<UInt16, UInt16>::const_iterator it = CodeTable.begin();
    UInt first = 0;
    bool started = false;
    while (!it.is_end())
    {
        UInt16 c = it->first;
        if (!started)
        {
            first = c;
            started = true;
        }
        else if (last != c - 1)
        {
            ranges.push_back(GFxCharRange((UInt16)first, last));
            started = false;
            continue;
        }
        last = c;
        ++it;
    }
    if (started)
    {
        ranges.push_back(GFxCharRange((UInt16)first, last));
    }
    GAlg::QuickSort(ranges, GFxCharRangeLess());
    return GFx_FormatCharRanges(ranges);
}

// From src/ThirdParty_Scaleform/0x009B0260_GFx_CalcHeightRatio.cpp
// FUNCTION: 0x009B0260 GFx_CalcHeightRatio<GMatrix2D>
template <class Matrix> static Float GFx_CalcHeightRatio(const Matrix &matrix)
{
    Matrix mat2(matrix);
    mat2.M_[0][2] = 0;
    mat2.M_[1][2] = 0;
    GPointF p01 = mat2.Transform(GPointF(0, 1));
    GPointF p10 = mat2.Transform(GPointF(1, 0));
    return fabsf(GMath2D::CalcLinePointDistance(0, 0, p10.x, p10.y, p01.x, p01.y));
}

Float EmitCaller(const GMatrix2D &m)
{
    return GFx_CalcHeightRatio(m);
}
