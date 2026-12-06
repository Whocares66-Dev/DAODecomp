// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxTagLoaders.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxSprite.h"
#include "GFxJpegSupport.h"
#include "gfx/GJPEGUtil.h"
#include "GFxZlibSupport.h"
#include "gfx/GFile.h"
#include "gfx/GFxFontResource.h"
#include "gfx/GFxFontCompactor.h"
#include "gfx/GImage.h"
#include "gfx/GTLTypes.h"
#include <string.h>
#include "gfx/GFxButton.h"
#include "gfx/GFxMorphCharacter.h"
#include "gfx/GFxText.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxConstShapeCharacterDef.h"
#include "gfx/GFxRenderConfig.h"
#include "GFxPreprocessParams.h"

// The same empty loader handles End, Protect and ExporterInfo.
// Shared ICF stub folded to 0x00738C90.
// FUNCTION: 0x00738C90
void GSTDCALL GFx_NullLoader(GFxLoadProcess *, const GFxTagInfo &)
{
}

// FUNCTION: 0x00910080 GFxResource::GetKey

// FUNCTION: 0x009100C0 GASExecuteTag::ExecuteWithPriority

// FUNCTION: 0x009100D0 GASExecuteTag::GetPlaceObject2_DepthId

// FUNCTION: 0x009100F0 GFxButtonCharacterDef::SetScale9Grid

// FUNCTION: 0x00910130 GFxSpriteDef::SetScale9Grid

// FUNCTION: 0x00910170 GFxLoadProcess::GetStream

// FUNCTION: 0x009101C0 GFxLoadProcess::ReadU32

// FUNCTION: 0x00910240
void GFxResourceHandle::Assign(const GFxResourceHandle &other)
{
    if (other.HType == RH_Pointer && other.pResource)
        other.pResource->AddRef();
    if (HType == RH_Pointer && pResource)
        pResource->Release();
    HType = other.HType;
    BindIndex = other.BindIndex;
}

// Both executable tags share this inline virtual dispatcher.
// FUNCTION: 0x009102C0 GFxRemoveObject2::ExecuteState

// FUNCTION: 0x009102D0 GASExecuteTag::`scalar deleting destructor'

// FUNCTION: 0x009102F0
void GSTDCALL GFx_FrameLabelLoader(GFxLoadProcess *load, const GFxTagInfo &)
{
    char *label = load->GetStream()->ReadString();
    load->AddFrameName(label, load->GetLog());
    GFREE(label);
}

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

// FUNCTION: 0x009104C0 std::garray_base<unsigned char,std::garray<unsigned char> >::reserve

// FUNCTION: 0x00910540 GFxLogBase<GFxStream>::LogParse

// FUNCTION: 0x00910580 GFxLogBase<GFxLoadProcess>::LogError

// FUNCTION: 0x009105B0 GFxLogBase<GFxLoadProcess>::LogWarning

// FUNCTION: 0x009105E0 GFxLogBase<GFxLoadProcess>::LogParse

// Returns MakeTypeCode(RT_ShapeDef) == 0x8500 for GFxShapeCharacterDef /
// GFxConstShapeCharacterDef slot 2.
// FUNCTION: 0x009106F0
UInt GFxShapeCharacterDef::GetResourceTypeCode() const
{
    return MakeTypeCode(RT_ShapeDef);
}

// FUNCTION: 0x00910700
void GSTDCALL GFx_JpegTablesLoader(GFxLoadProcess *load, const GFxTagInfo &tag)
{
    GFxJpegSupport *jpeg = static_cast<GFxJpegSupport *>(load->GetLoadStates()->pJpegSupport.GetPtr());
    if (!jpeg)
    {
        load->LogError("Error: Jpeg System is not installed - can't load jpeg image data\n");
        return;
    }
    if (tag.TagLength > 0)
    {
        GFxStream *stream = load->GetStream();
        load->SetJpegLoader(jpeg->CreateSwfJpeg2HeaderOnly(stream->GetUnderlyingFile()));
    }
}

// FUNCTION: 0x00910760
void GSTDCALL GFx_DefineBitsJpegLoader(GFxLoadProcess *p, const GFxTagInfo &)
{
    UInt16 id = p->ReadU16();
    GFxJpegSupport *jpeg = static_cast<GFxJpegSupport *>(p->GetLoadStates()->pJpegSupport.GetPtr());
    GImage *image = 0;
    if (!jpeg)
        p->GetStream()->LogError("Error: Jpeg System is not installed - can't load jpeg image data\n");
    else
    {
        p->GetStream()->SyncFileStream();
        GJPEGInput *input = p->GetJpegLoader();
        if (!input)
            image = jpeg->ReadJpeg(p->GetStream()->GetUnderlyingFile());
        else
        {
            input->DiscardPartialBuffer();
            image = jpeg->ReadSwfJpeg2WithTables(input);
        }
    }
    p->AddImageResource(GFxResourceId(id), image);
    if (image)
        image->Release();
}

// FUNCTION: 0x00910850
void GSTDCALL GFx_DefineBitsJpeg2Loader(GFxLoadProcess *p, const GFxTagInfo &)
{
    UInt16 id = p->ReadU16();
    p->LogParse("  GFx_DefineBitsJpeg2Loader: charid = %d pos = 0x%x\n", id, p->GetStream()->Tell());
    GFxJpegSupport *jpeg = static_cast<GFxJpegSupport *>(p->GetLoadStates()->pJpegSupport.GetPtr());
    GImage *image = 0;
    if (!jpeg)
        p->LogError("Error: Jpeg system is not installed - can't load jpeg image data\n");
    else
        image = jpeg->ReadSwfJpeg2(p->GetStream()->GetUnderlyingFile());
    p->AddImageResource(GFxResourceId(id), image);
    if (image)
        image->Release();
}

// FUNCTION: 0x00910930
void GFxShapeCharacterDef::vf09_00910930(const GRectF *bounds)
{
    shape.vf02_00455850(bounds);
}

// FUNCTION: 0x00910940
const UByte *GFxConstShapeCharacterDef::vf18_00910940() const
{
    return shape.vf16();
}

// FUNCTION: 0x00910950
UInt GFxShapeCharacterDef::vf19_00910950() const
{
    return shape.vf17();
}

// FUNCTION: 0x00910960
void GFxShapeCharacterDef::vf20_00910960(UInt *a, UInt *b) const
{
    shape.vf18(a, b);
}

// FUNCTION: 0x009109A0
void GSTDCALL GFx_DefineShapeMorphLoader(GFxLoadProcess *load, const GFxTagInfo &tag)
{
    UInt16 id = load->ReadU16();
    load->LogParse("  ShapeMorphLoader: id = %d\n", id);
    GFxMorphCharacterDef *shape = new GFxMorphCharacterDef;
    shape->Read(load, tag, true);
    load->AddResource(GFxResourceId(id), shape);
    if (shape)
        shape->Release();
}

// FUNCTION: 0x00910A50
void GSTDCALL GFx_DefineFontLoader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    UInt16 fontId = p->ReadU16();
    p->LogParse("  Font: id = %d\n", fontId);

    bool glyphsStripped = false;
    const GFxExporterInfo *pexporterInfo = p->GetExporterInfo();
    if (pexporterInfo && (pexporterInfo->ExportFlags & GFxExporterInfo::EXF_GlyphsStripped))
        glyphsStripped = true;

    GFxFont *pfont;
    if (tagInfo.TagType == GFxTag_DefineCompactedFont)
    {
        GFxFontDataCompactedGfx *pf = new GFxFontDataCompactedGfx;
        pfont = pf;
        pf->Read(p, tagInfo);
    }
    else if ((tagInfo.TagType == GFxTag_DefineFont2 || tagInfo.TagType == GFxTag_DefineFont3) && !glyphsStripped &&
             p->GetBindStates()->pFontCompactorParams)
    {
        GFxFontDataCompactedSwf *pf = new GFxFontDataCompactedSwf;
        pfont = pf;
        pf->Read(p, tagInfo);
    }
    else
    {
        GFxFontData *pf = new GFxFontData;
        pfont = pf;
        pf->Read(p, tagInfo);
    }
    p->AddFontDataResource(GFxResourceId(fontId), pfont);
    if (pfont)
        pfont->Release();
}

// FUNCTION: 0x00910BE0
void GSTDCALL GFx_DefineFontInfoLoader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    GFxResourceId id(p->ReadU16());
    GFxFontData *font = p->GetFontData(id);
    if (font)
        font->ReadFontInfo(p->GetStream(), tagInfo.TagType);
    else
        p->LogError("GFx_DefineFontInfoLoader: can't find GFxFontResource w/ id %d\n", id.GetIdValue());
}

// FUNCTION: 0x00910C80
void GSTDCALL GFx_SpriteLoader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    GUNUSED(tagInfo);
    GFxResourceId characterId(p->ReadU16());
    p->LogParse("  sprite\n  char id = %d\n", characterId.GetIdIndex());
    GPtr<GFxSpriteDef> ch = *new GFxSpriteDef(p->GetDataDef_Unsafe());
    ch->Read(p, characterId);
    p->AddCharacter(characterId, ch);
}

// FUNCTION: 0x00910D30
void GSTDCALL GFx_ButtonCharacterLoader(GFxLoadProcess *load, const GFxTagInfo &tag)
{
    UInt16 id = load->ReadU16();
    load->LogParse("  button GFxCharacter loader: CharId = %d\n", id);
    GFxButtonCharacterDef *definition = new GFxButtonCharacterDef;
    definition->Read(load, tag.TagType);
    load->AddResource(GFxResourceId(id), definition);
    if (definition)
        definition->Release();
}

// Reads the exported symbol names of a SWF export tag and registers them.
// FUNCTION: 0x00910DE0
void GSTDCALL GFx_ExportLoader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    GUNUSED(tagInfo);

    UInt countVar = p->ReadU16();
    p->LogParse("  export: count = %d\n", countVar);

    for (UInt iVar = 0; iVar < countVar; iVar++)
    {
        UInt16 idVar = p->ReadU16();
        char *symbolNameVar = p->GetStream()->ReadString();
        p->LogParse("  export: id = %d, name = %s\n", idVar, symbolNameVar);

        GFxResourceId ridVar(idVar);
        GFxResourceHandle hresVar;
        if (p->GetResourceHandle(&hresVar, ridVar))
        {
            p->ExportResource(GFxString(symbolNameVar), ridVar, hresVar);
        }
        else
        {
            p->LogError("Export error: don't know how to export GFxResource '%s'\n", symbolNameVar);
        }
        GFREE(symbolNameVar);
    }
}

// FUNCTION: 0x00910F50
void GSTDCALL GFx_FileAttributesLoader(GFxLoadProcess *p, const GFxTagInfo &)
{
    UInt16 flags = p->ReadU16();
    p->SetFileAttributes(flags);
    if (flags)
    {
        p->LogParse("  fileAttr:");
        char separator = ' ';
        if (flags & 1)
        {
            p->LogParse("%cUseNetwork", separator);
            separator = ',';
        }
        if (flags & 0x10)
            p->LogParse("%cHasMetadata", separator);
        p->LogParse("\n");
    }
}

// FUNCTION: 0x00911000
void GSTDCALL GFx_MetadataLoader(GFxLoadProcess *p, const GFxTagInfo &)
{
    int end = p->GetStream()->GetTagEndPosition();
    int length = end - p->GetStream()->Tell();
    UByte *data = static_cast<UByte *>(GMemory::Alloc(length + 1));
    if (data)
    {
        for (int i = 0; i < length; ++i)
            data[i] = p->ReadU8();
        p->SetMetadata(data, length);
        data[length >= 255 ? 255 : length] = 0;
        p->LogParse("  metadata: %s\n", data);
        GMemory::Free(data);
    }
}

// FUNCTION: 0x009110D0
void GSTDCALL GFx_DefineExternalImageLoader(GFxLoadProcess *load, const GFxTagInfo &tag)
{
    GFxStream *stream = load->GetStream();
    UInt16 id = load->ReadU16();
    GFxResourceId resourceId(id);
    UInt16 format = load->ReadU16();
    UInt16 width = load->ReadU16();
    UInt16 height = load->ReadU16();
    char *exportName = stream->ReadStringWithLength();
    char *fileName = stream->ReadStringWithLength();
    stream->LogParse("  DefineExternalImage: tagInfo.TagType = %d, id = 0x%X, "
                     "fmt = %d, name = '%s', exp = '%s', w = %d, h = %d\n",
                     tag.TagType, id, format, fileName, exportName, width, height);
    GFx_CreateImageFileResource(load, resourceId, fileName, exportName, format, width, height);
    if (fileName)
        GFREE(fileName);
    if (exportName)
        GFREE(exportName);
}

UInt16 g_swfTagToLoaderIndex[256] = {
    0xFF00, 0xFF00, 0x7F80, 0x5500, 0x3FC0, 0x3300, 0x2A80, 0x246D, 0x1FE0, 0x1C55, 0x1980, 0x172E, 0x1540, 0x139D,
    0x1236, 0x1100, 0x0FF0, 0x0F00, 0x0E2A, 0x0D6B, 0x0CC0, 0x0C24, 0x0B97, 0x0B16, 0x0AA0, 0x0A33, 0x09CE, 0x0971,
    0x091B, 0x08CB, 0x0880, 0x0839, 0x07F8, 0x07BA, 0x0780, 0x0749, 0x0715, 0x06E4, 0x06B5, 0x0689, 0x0660, 0x0638,
    0x0612, 0x05EE, 0x05CB, 0x05AA, 0x058B, 0x056C, 0x0550, 0x0534, 0x0519, 0x0500, 0x04E7, 0x04CF, 0x04B8, 0x04A2,
    0x048D, 0x0479, 0x0465, 0x0452, 0x0440, 0x042E, 0x041C, 0x040C, 0x03FC, 0x03EC, 0x03DD, 0x03CE, 0x03C0, 0x03B2,
    0x03A4, 0x0397, 0x038A, 0x037E, 0x0372, 0x0366, 0x035A, 0x034F, 0x0344, 0x033A, 0x0330, 0x0325, 0x031C, 0x0312,
    0x0309, 0x0300, 0x02F7, 0x02EE, 0x02E5, 0x02DD, 0x02D5, 0x02CD, 0x02C5, 0x02BD, 0x02B6, 0x02AF, 0x02A8, 0x02A0,
    0x029A, 0x0293, 0x028C, 0x0286, 0x0280, 0x0279, 0x0273, 0x026D, 0x0267, 0x0262, 0x025C, 0x0256, 0x0251, 0x024C,
    0x0246, 0x0241, 0x023C, 0x0237, 0x0232, 0x022D, 0x0229, 0x0224, 0x0220, 0x021B, 0x0217, 0x0212, 0x020E, 0x020A,
    0x0206, 0x0202, 0x01FE, 0x01FA, 0x01F6, 0x01F2, 0x01EE, 0x01EA, 0x01E7, 0x01E3, 0x01E0, 0x01DC, 0x01D9, 0x01D5,
    0x01D2, 0x01CE, 0x01CB, 0x01C8, 0x01C5, 0x01C2, 0x01BF, 0x01BC, 0x01B9, 0x01B6, 0x01B3, 0x01B0, 0x01AD, 0x01AA,
    0x01A7, 0x01A5, 0x01A2, 0x019F, 0x019D, 0x019A, 0x0198, 0x0195, 0x0192, 0x0190, 0x018E, 0x018B, 0x0189, 0x0186,
    0x0184, 0x0182, 0x0180, 0x017D, 0x017B, 0x0179, 0x0177, 0x0175, 0x0172, 0x0170, 0x016E, 0x016C, 0x016A, 0x0168,
    0x0166, 0x0164, 0x0162, 0x0160, 0x015E, 0x015D, 0x015B, 0x0159, 0x0157, 0x0155, 0x0154, 0x0152, 0x0150, 0x014E,
    0x014D, 0x014B, 0x0149, 0x0148, 0x0146, 0x0144, 0x0143, 0x0141, 0x0140, 0x013E, 0x013C, 0x013B, 0x0139, 0x0138,
    0x0136, 0x0135, 0x0133, 0x0132, 0x0131, 0x012F, 0x012E, 0x012C, 0x012B, 0x012A, 0x0128, 0x0127, 0x0126, 0x0124,
    0x0123, 0x0122, 0x0120, 0x011F, 0x011E, 0x011D, 0x011B, 0x011A, 0x0119, 0x0118, 0x0116, 0x0115, 0x0114, 0x0113,
    0x0112, 0x0111, 0x0110, 0x010E, 0x010D, 0x010C, 0x010B, 0x010A, 0x0109, 0x0108, 0x0107, 0x0106, 0x0105, 0x0104,
    0x0103, 0x0102, 0x0101, 0x0100};

static inline void UndoAlphaChannel(UByte *pixel, UByte alpha)
{
    UInt inv = g_swfTagToLoaderIndex[alpha];
    pixel[0] = UByte((inv * ((pixel[0] <= alpha) ? pixel[0] : alpha)) >> 8);
    pixel[1] = UByte((inv * ((pixel[1] <= alpha) ? pixel[1] : alpha)) >> 8);
    pixel[2] = UByte((inv * ((pixel[2] <= alpha) ? pixel[2] : alpha)) >> 8);
}

// FUNCTION: 0x00911290
void GSTDCALL GFx_DefineExternalGradientImageLoader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    GFxStream *in = p->GetStream();
    UInt gradientId = in->ReadU16();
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

// FUNCTION: 0x009113C0
void GSTDCALL GFx_DefineGradientMapLoader(GFxLoadProcess *load, const GFxTagInfo &)
{
    load->LogWarning("Deprecated tag 1004 - DefineGradientMapLoader encountered, ignored\n");
}

// FUNCTION: 0x009113E0
void GSTDCALL GFx_Scale9GridLoader(GFxLoadProcess *load, const GFxTagInfo &)
{
    GFxStream *stream = load->GetStream();
    UInt id = stream->ReadU16();
    GRectF rect;
    stream->ReadRect(&rect);
    if (stream->IsVerboseParse())
        load->LogParse("Scale9GridLoader, id=%d, x=%d, y=%d, w=%d, h=%d\n", id, (int)rect.Left, (int)rect.Top,
                       (int)rect.Right, (int)rect.Bottom);

    if (rect.Left >= rect.Right)
    {
        load->LogWarning("Scale9Grid has negative width %f\n", (rect.Right - rect.Left) / 20.0);
        return;
    }
    if (rect.Top >= rect.Bottom)
    {
        load->LogWarning("Scale9Grid has negative height %f\n", (rect.Bottom - rect.Top) / 20.0);
        return;
    }

    GFxResourceHandle handle;
    if (load->GetResourceHandle(&handle, GFxResourceId(id)))
    {
        GFxResource *resource = handle.GetResourcePtr();
        if (!resource)
            return;
        if ((resource->GetResourceTypeCode() & 0xff00) == 0x8400)
            static_cast<GFxSpriteDef *>(resource)->SetScale9Grid(rect);
        else if ((resource->GetResourceTypeCode() & 0xff00) == 0x8100)
            static_cast<GFxButtonCharacterDef *>(resource)->SetScale9Grid(rect);
    }
}

// FUNCTION: 0x00911590 std::garray<unsigned char>::resize_impl

void GFx_UndoAlphaPremultiply(GImage *pimage);

void GFx_UndoAlphaPremultiply(GImage *pimage);

// FUNCTION: 0x00911600 std::garray<GFxTextureGlyph>::resize_impl

// FUNCTION: 0x009117E0
void GSTDCALL GFx_DefineShapeLoader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    UInt16 characterId = p->ReadU16();
    p->LogParse("  ShapeLoader: id = %d\n", characterId);

    GFxConstShapeCharacterDef *ch = new GFxConstShapeCharacterDef;
    int pos = p->Tell();
    int end = tagInfo.TagDataOffset + tagInfo.TagLength;
    GFxTagType tagType = tagInfo.TagType;
    ch->shape.Read(p, tagType, end - pos, true);

    GFxPreprocessParams *ppreprocess = p->GetLoadStates()->GetPreprocessParams();
    if (ppreprocess)
    {
        GFxRenderConfig config(ppreprocess->GetTessellateEdgeAA() ? GFxRenderConfig::RF_EdgeAA : 0, ~0U, ~0U);
        ch->vf10_0094C510(ppreprocess->GetTessellateScale(), config);
    }

    p->LogParse("  bound rect:");
    p->GetStream()->LogParseClass(ch->shape.Bound);

    p->AddResource(GFxResourceId(characterId), ch);
    if (ch)
        ch->Release();
}

// FUNCTION: 0x00911A00
void GSTDCALL GFx_SetBackgroundColorLoader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    GUNUSED(tagInfo);
    GFxSetBackgroundColor *t = p->AllocTag<GFxSetBackgroundColor>();
    t->Read(p);
    p->AddExecuteTag(t);
}

// FUNCTION: 0x00911A70
void GSTDCALL GFx_PlaceObject2Loader(GFxLoadProcess *load, const GFxTagInfo &tag)
{
    if (tag.TagType == 4)
        load->LogParse("  PlaceObject\n");
    else if (tag.TagType == 0x1a)
        load->LogParse("  PlaceObject2\n");
    else if (tag.TagType == 0x46)
        load->LogParse("  PlaceObject3\n");
    GFxPlaceObject2 *place = load->AllocTag<GFxPlaceObject2>();
    place->Read(load, tag.TagType);
    load->AddExecuteTag(place);
}

// FUNCTION: 0x00911B20
void GSTDCALL GFx_RemoveObject2Loader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    GFxRemoveObject2 *t = p->AllocTag<GFxRemoveObject2>();
    t->Read(p, tagInfo.TagType);
    p->LogParse("  RemoveObject2(%d)\n", t->Depth);
    p->AddExecuteTag(t);
}

// FUNCTION: 0x00911BC0 GFxTextureGlyphData::GFxTextureGlyphData

// FUNCTION: 0x00911C10
void GFx_UndoAlphaPremultiply(GImage *pimage)
{
    if (pimage->Format != GImage::Image_ARGB_8888)
        return;

    UInt x, y;
    UInt stride = pimage->Width * 4 + 8;

    GTL::garray<UByte> scratch;
    scratch.resize((pimage->Height + 2) * stride);
    if (scratch.size() == 0)
        return;

    memset(&scratch[0], 0, stride);
    memset(&scratch[(pimage->Height + 1) * stride], 0, stride);

    for (y = 0; y < pimage->Height; ++y)
    {
        UByte *dstRow = &scratch[(y + 1) * stride];
        memcpy(dstRow + 4, pimage->GetScanline(y), pimage->Width * 4);
        dstRow[0] = dstRow[1] = dstRow[2] = dstRow[3] = 0;
        dstRow += stride - 4;
        dstRow[0] = dstRow[1] = dstRow[2] = dstRow[3] = 0;
    }

    for (y = 0; y < pimage->Height; ++y)
    {
        UByte *imgRow = pimage->GetScanline(y);
        const UByte *srcRow = &scratch[(y + 1) * stride];
        for (x = 0; x < pimage->Width; ++x)
        {
            const UByte *c = srcRow + x * 4 + 4;
            UByte *out = imgRow + x * 4;

            if (out[3] < 16)
            {
                const UByte *tl = c - stride - 4;
                const UByte *tm = c - stride;
                const UByte *tr = c - stride + 4;
                const UByte *ml = c - 4;
                const UByte *mr = c + 4;
                const UByte *bl = c + stride - 4;
                const UByte *bm = c + stride;
                const UByte *br = c + stride + 4;

                UInt alphaSum = UInt(tl[3]) + tm[3] + tr[3] + ml[3] + c[3] + mr[3] + bl[3] + bm[3] + br[3];
                if (alphaSum)
                {
                    UInt r = ((tl[0] + tm[0] + tr[0] + ml[0] + c[0] + mr[0] + bl[0] + bm[0] + br[0]) << 8) / alphaSum;
                    UInt g = ((tl[1] + tm[1] + tr[1] + ml[1] + c[1] + mr[1] + bl[1] + bm[1] + br[1]) << 8) / alphaSum;
                    UInt b = ((tl[2] + tm[2] + tr[2] + ml[2] + c[2] + mr[2] + bl[2] + bm[2] + br[2]) << 8) / alphaSum;
                    out[0] = UByte((r <= 255) ? r : 255);
                    out[1] = UByte((g <= 255) ? g : 255);
                    out[2] = UByte((b <= 255) ? b : 255);
                }
            }
            else
            {
                UndoAlphaChannel(out, out[3]);
            }
        }
    }
}

// FUNCTION: 0x00911F80
void GSTDCALL GFx_DefineBitsJpeg3Loader(GFxLoadProcess *p, const GFxTagInfo &)
{
    UInt16 id = p->ReadU16();
    p->LogParse("  GFx_DefineBitsJpeg3Loader: charid = %d pos = 0x%x\n", id, p->GetStream()->Tell());
    UInt32 compressedOffset = p->ReadU32();
    int end = p->GetStream()->Tell() + compressedOffset;

    GImage *image = 0;
    GFxZlibSupport *zlib = p->GetLoadStates()->GetZlibSupport();
    if (!zlib)
        p->LogError("Error: GFxZlibState is not set - can't load zipped image data\n");
    else
    {
        GFxJpegSupport *jpeg = static_cast<GFxJpegSupport *>(p->GetLoadStates()->pJpegSupport.GetPtr());
        if (!jpeg)
            p->LogError("Error: Jpeg System is not installed - can't load jpeg image data\n");
        else
        {
            image = jpeg->ReadSwfJpeg3(p->GetStream()->GetUnderlyingFile());
            p->GetStream()->SetPosition(end);
            int count = image->Height * image->Width;
            UByte *alpha = static_cast<UByte *>(GMemory::Alloc(count));
            zlib->InflateWrapper(p->GetStream(), alpha, count);
            for (int i = 0; i < count; ++i)
                image->pData[i * 4 + 3] = alpha[i];
            GFx_UndoAlphaPremultiply(image);
            GMemory::Free(alpha);
        }
    }
    p->AddImageResource(GFxResourceId(id), image);
    if (image)
        image->Release();
}

// FUNCTION: 0x00912110
void GSTDCALL GFx_DefineBitsLossless2Loader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    UInt16 bitmapCharacterId = p->ReadU16();
    UByte bitmapFormat = p->ReadU8();
    UInt16 width = p->ReadU16();
    UInt16 height = p->ReadU16();

    p->LogParse("  DefBitsLossless2: tagInfo.TagType = %d, id = %d, fmt = %d, w "
                "= %d, h = %d\n",
                tagInfo.TagType, bitmapCharacterId, bitmapFormat, width, height);

    GFxZlibSupport *pzlib = p->GetLoadStates()->GetZlibSupport();
    GPtr<GImage> pimage;

    if (!pzlib)
    {
        p->LogError("Error: GFxZlibState is not set - can't load zipped image data\n");
    }
    else if (tagInfo.TagType == GFxTag_DefineBitsLossless)
    {
        pimage = *GImage::Create(GImage::Image_RGB_888, width, height);

        if (bitmapFormat == 3)
        {
            int colorTableSize = p->ReadU8() + 1;
            int pitch = (width + 3) & ~3;
            int bufferBytes = colorTableSize * 3 + pitch * height;
            UByte *buffer = (UByte *)GALLOC(bufferBytes);

            pzlib->InflateWrapper(p->GetStream(), buffer, bufferBytes);

            UByte *colorTable = buffer;
            for (int j = 0; j < height; j++)
            {
                UByte *imageInRow = buffer + colorTableSize * 3 + j * pitch;
                UByte *imageOutRow = pimage->GetScanline(j);
                for (int i = 0; i < width; i++)
                {
                    UByte pixel = imageInRow[i];
                    imageOutRow[i * 3 + 0] = colorTable[pixel * 3 + 0];
                    imageOutRow[i * 3 + 1] = colorTable[pixel * 3 + 1];
                    imageOutRow[i * 3 + 2] = colorTable[pixel * 3 + 2];
                }
            }

            GFREE(buffer);
        }
        else if (bitmapFormat == 4)
        {
            int pitch = (width * 2 + 3) & ~3;
            int bufferBytes = pitch * height;
            UByte *buffer = (UByte *)GALLOC(bufferBytes);

            pzlib->InflateWrapper(p->GetStream(), buffer, bufferBytes);

            for (int j = 0; j < height; j++)
            {
                UByte *imageInRow = buffer + j * pitch;
                UByte *imageOutRow = pimage->GetScanline(j);
                for (int i = 0; i < width; i++)
                {
                    UInt16 pixel = imageInRow[i * 2] | (imageInRow[i * 2 + 1] << 8);
                    imageOutRow[i * 3 + 0] = UByte((pixel >> 7) & 0xF8);
                    imageOutRow[i * 3 + 1] = UByte((pixel >> 2) & 0xF8);
                    imageOutRow[i * 3 + 2] = UByte(pixel << 3);
                }
            }

            GFREE(buffer);
        }
        else if (bitmapFormat == 5)
        {
            int pitch = width * 4;
            int bufferBytes = pitch * height;
            UByte *buffer = (UByte *)GALLOC(bufferBytes);

            pzlib->InflateWrapper(p->GetStream(), buffer, bufferBytes);

            UByte *imageInRow = buffer;
            for (int j = 0; j < height; j++, imageInRow += pitch)
            {
                UByte *imageOutRow = pimage->GetScanline(j);
                for (int i = 0; i < width; i++)
                {
                    UByte r = imageInRow[i * 4 + 1];
                    UByte g = imageInRow[i * 4 + 2];
                    UByte b = imageInRow[i * 4 + 3];
                    imageOutRow[i * 3 + 0] = r;
                    imageOutRow[i * 3 + 1] = g;
                    imageOutRow[i * 3 + 2] = b;
                }
            }

            GFREE(buffer);
        }
    }
    else
    {
        pimage = *GImage::Create(GImage::Image_ARGB_8888, width, height);

        if (bitmapFormat == 3)
        {
            int colorTableSize = p->ReadU8() + 1;
            int pitch = (width + 3) & ~3;
            int bufferBytes = colorTableSize * 4 + pitch * height;
            UByte *buffer = (UByte *)GALLOC(bufferBytes);

            pzlib->InflateWrapper(p->GetStream(), buffer, bufferBytes);

            UByte *colorTable = buffer;
            for (int j = 0; j < height; j++)
            {
                UByte *imageInRow = buffer + colorTableSize * 4 + j * pitch;
                UByte *imageOutRow = pimage->GetScanline(j);
                for (int i = 0; i < width; i++)
                {
                    UByte pixel = imageInRow[i];
                    imageOutRow[i * 4 + 0] = colorTable[pixel * 4 + 0];
                    imageOutRow[i * 4 + 1] = colorTable[pixel * 4 + 1];
                    imageOutRow[i * 4 + 2] = colorTable[pixel * 4 + 2];
                    imageOutRow[i * 4 + 3] = colorTable[pixel * 4 + 3];
                }
            }

            GFREE(buffer);
        }
        else if (bitmapFormat == 4)
        {
            int pitch = (width * 2 + 3) & ~3;
            int bufferBytes = pitch * height;
            UByte *buffer = (UByte *)GALLOC(bufferBytes);

            pzlib->InflateWrapper(p->GetStream(), buffer, bufferBytes);

            for (int j = 0; j < height; j++)
            {
                UByte *imageInRow = buffer + j * pitch;
                UByte *imageOutRow = pimage->GetScanline(j);
                for (int i = 0; i < width; i++)
                {
                    UInt16 pixel = imageInRow[i * 2] | (imageInRow[i * 2 + 1] << 8);
                    imageOutRow[i * 4 + 0] = 255;
                    imageOutRow[i * 4 + 1] = UByte((pixel >> 7) & 0xF8);
                    imageOutRow[i * 4 + 2] = UByte((pixel >> 2) & 0xF8);
                    imageOutRow[i * 4 + 3] = UByte(pixel << 3);
                }
            }

            GFREE(buffer);
        }
        else if (bitmapFormat == 5)
        {
            pzlib->InflateWrapper(p->GetStream(), pimage->pData, width * height * 4);

            for (int j = 0; j < height; j++)
            {
                UByte *imageOutRow = pimage->GetScanline(j);
                for (int i = 0; i < width; i++)
                {
                    UByte a = imageOutRow[i * 4 + 0];
                    UByte r = imageOutRow[i * 4 + 1];
                    UByte g = imageOutRow[i * 4 + 2];
                    UByte b = imageOutRow[i * 4 + 3];
                    imageOutRow[i * 4 + 0] = r;
                    imageOutRow[i * 4 + 1] = g;
                    imageOutRow[i * 4 + 2] = b;
                    imageOutRow[i * 4 + 3] = a;
                }
            }

            GFx_UndoAlphaPremultiply(pimage);
        }
    }

    p->AddImageResource(GFxResourceId(bitmapCharacterId), pimage);
}

void GSTDCALL GFx_DefineEditTextLoader(GFxLoadProcess *load, const GFxTagInfo &tag);

void GSTDCALL GFx_CSMTextSettings(GFxLoadProcess *load, const GFxTagInfo &);

// 0x00C16DB0. Null slots reach the caller's unhandled-tag path.
GFx_TagLoaderFunction GFx_SWF_TagLoaderTable[GFxTag_SWF_TagTableEnd] = {
    GFx_NullLoader,                // 0 End
    0,                             // 1 EndFrame
    GFx_DefineShapeLoader,         // 2 DefineShape
    0,                             // 3
    GFx_PlaceObject2Loader,        // 4 PlaceObject
    GFx_RemoveObject2Loader,       // 5 RemoveObject
    GFx_DefineBitsJpegLoader,      // 6 DefineBitsJpeg
    GFx_ButtonCharacterLoader,     // 7 ButtonCharacter
    GFx_JpegTablesLoader,          // 8 JpegTables
    GFx_SetBackgroundColorLoader,  // 9 SetBackgroundColor
    GFx_DefineFontLoader,          // 10 DefineFont
    GFx_DefineTextLoader,          // 11 DefineText
    GFx_DoActionLoader,            // 12 DoAction
    GFx_DefineFontInfoLoader,      // 13 DefineFontInfo
    0,                             // 14 DefineSound
    0,                             // 15 StartSound
    0,                             // 16
    0,                             // 17 ButtonSound
    0,                             // 18
    0,                             // 19
    GFx_DefineBitsLossless2Loader, // 20 DefineBitsLossless
    GFx_DefineBitsJpeg2Loader,     // 21 DefineBitsJpeg2
    GFx_DefineShapeLoader,         // 22 DefineShape2
    0,                             // 23
    GFx_NullLoader,                // 24 Protect
    0,                             // 25
    GFx_PlaceObject2Loader,        // 26 PlaceObject2
    0,                             // 27
    GFx_RemoveObject2Loader,       // 28 RemoveObject2
    0,                             // 29
    0,                             // 30
    0,                             // 31
    GFx_DefineShapeLoader,         // 32 DefineShape3
    GFx_DefineTextLoader,          // 33 DefineText2
    GFx_ButtonCharacterLoader,     // 34 ButtonCharacter2
    GFx_DefineBitsJpeg3Loader,     // 35 DefineBitsJpeg3
    GFx_DefineBitsLossless2Loader, // 36 DefineBitsLossless2
    GFx_DefineEditTextLoader,      // 37 DefineEditText
    0,                             // 38
    GFx_SpriteLoader,              // 39 Sprite
    0,                             // 40
    0,                             // 41
    0,                             // 42
    GFx_FrameLabelLoader,          // 43 FrameLabel
    0,                             // 44
    0,                             // 45
    GFx_DefineShapeMorphLoader,    // 46 DefineShapeMorph
    0,                             // 47
    GFx_DefineFontLoader,          // 48 DefineFont2
    0,                             // 49
    0,                             // 50
    0,                             // 51
    0,                             // 52
    0,                             // 53
    0,                             // 54
    0,                             // 55
    GFx_ExportLoader,              // 56 Export
    GFx_ImportLoader,              // 57 Import
    0,                             // 58
    GFx_DoInitActionLoader,        // 59 DoInitAction
    0,                             // 60
    0,                             // 61
    GFx_DefineFontInfoLoader,      // 62 DefineFontInfo2
    0,                             // 63
    0,                             // 64
    0,                             // 65
    0,                             // 66
    0,                             // 67
    0,                             // 68
    GFx_FileAttributesLoader,      // 69 FileAttributes
    GFx_PlaceObject2Loader,        // 70 PlaceObject3
    GFx_ImportLoader,              // 71 Import2
    0,                             // 72
    0,                             // 73
    GFx_CSMTextSettings,           // 74 CSMTextSettings
    GFx_DefineFontLoader,          // 75 DefineFont3
    0,                             // 76
    GFx_MetadataLoader,            // 77 Metadata
    GFx_Scale9GridLoader,          // 78 DefineScale9Grid
    0,                             // 79
    0,                             // 80
    0,                             // 81
    0,                             // 82
    GFx_DefineShapeLoader,         // 83 DefineShape4
    GFx_DefineShapeMorphLoader,    // 84 DefineShapeMorph2
};

void GSTDCALL GFx_FontTextureInfoLoader(GFxLoadProcess *p, const GFxTagInfo &tagInfo);

// 0x00C16F04, indexed from GFxTag_GFX_TagTableBegin.
GFx_TagLoaderFunction GFx_GFX_TagLoaderTable[] = {
    GFx_NullLoader,                        // 1000 ExporterInfo
    GFx_DefineExternalImageLoader,         // 1001 DefineExternalImage
    GFx_FontTextureInfoLoader,             // 1002 FontTextureInfo
    GFx_DefineExternalGradientImageLoader, // 1003 DefineExternalGradient
    GFx_DefineGradientMapLoader,           // 1004 DefineGradientMap
    GFx_DefineFontLoader,                  // 1005 DefineCompactedFont
};

// FUNCTION: 0x00912770
void GSTDCALL GFx_FontTextureInfoLoader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    GFxStream *in = p->GetStream();
    GFxResourceId textureId(in->ReadU32());
    UInt16 bitmapFormat = in->ReadU16();
    char *pimageFileName = in->ReadStringWithLength();

    GFxFontPackParams::TextureConfig tconfig;
    tconfig.TextureWidth = in->ReadU16();
    tconfig.TextureHeight = in->ReadU16();
    tconfig.PadPixels = in->ReadU8();
    tconfig.NominalSize = in->ReadU16();

    in->LogParse("  FontTextureInfo: tagInfo.TagType = %d, id = 0x%X, fmt = %d, "
                 "name = '%s', w = %d, h = %d\n",
                 tagInfo.TagType, textureId.GetIdValue(), bitmapFormat, pimageFileName, tconfig.TextureWidth,
                 tconfig.TextureHeight);

    GFxResourceHandle rh = GFx_CreateImageFileResource(p, textureId, pimageFileName, "", bitmapFormat,
                                                       (UInt16)tconfig.TextureWidth, (UInt16)tconfig.TextureHeight);

    GTL::garray<GPtr<GFxTextureGlyph> > texGlyphs;
    UInt numTexGlyphs = in->ReadU16();
    in->LogParse("  PadPixels = %d, nominal glyph size = %d, numTexGlyphs = %d\n", tconfig.PadPixels,
                 tconfig.NominalSize, numTexGlyphs);

    for (UInt i = 0; i < numTexGlyphs; i++)
    {
        GRectF uvBounds;
        uvBounds.Left = in->ReadFloat();
        uvBounds.Top = in->ReadFloat();
        uvBounds.Right = in->ReadFloat();
        uvBounds.Bottom = in->ReadFloat();

        GPointF uvOrigin;
        uvOrigin.x = in->ReadFloat();
        uvOrigin.y = in->ReadFloat();

        in->LogParse("  TEXGLYPH[%d]: uvBnd.Left = %f, uvBnd.Top = %f, uvBnd.Right "
                     "= %f, uvBnd.Bottom = %f\n",
                     i, uvBounds.Left, uvBounds.Top, uvBounds.Right, uvBounds.Bottom);
        in->LogParse("                uvOrigin.x = %f, uvOrigin.y = %f\n", uvOrigin.x, uvOrigin.y);

        GPtr<GFxTextureGlyph> pglyph = *new GFxTextureGlyph();
        pglyph->SetImageResource(rh);
        pglyph->UvBounds = uvBounds;
        pglyph->UvOrigin = uvOrigin;
        texGlyphs.push_back(pglyph);
    }

    UInt numFonts = in->ReadU16();
    in->LogParse("  NumFonts = %d\n", numFonts);

    for (UInt i = 0; i < numFonts; i++)
    {
        UInt fontId = in->ReadU16();
        GFxFontData *pfontData = p->GetFontData(GFxResourceId(fontId));
        if (pfontData)
        {
            GPtr<GFxTextureGlyphData> pdata = pfontData->GetTextureGlyphData();
            if (!pdata)
            {
                pdata = *new GFxTextureGlyphData(pfontData->GetGlyphShapeCount(), true);
                if (pdata)
                {
                    pdata->SetTextureConfig(tconfig);
                    pfontData->SetTextureGlyphData(pdata);
                }
            }
            if (pdata)
                pdata->AddTexture(textureId, rh);

            UInt numGlyphs = in->ReadU16();
            for (UInt j = 0; j < numGlyphs; j++)
            {
                UInt glyphIdx = in->ReadU16();
                UInt texGlyphIdx = in->ReadU16();
                if (pdata)
                    pdata->AddTextureGlyph(glyphIdx, *texGlyphs[texGlyphIdx]);
            }
        }
    }

    in->LogParse("\n");
    if (pimageFileName)
        GFREE(pimageFileName);
}

// FUNCTION: 0x009116F0 std::garray<GFxImportData::Symbol>::resize_impl
// FUNCTION: 0x00911970 GFxImportData::AddSymbol
// FUNCTION: 0x00912F70 GFxLoadProcess::AllocMovieDefClass<GFxImportData>

// FUNCTION: 0x00912FD0
void GSTDCALL GFx_ImportLoader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    GFxStream *pin = p->GetStream();
    char *psourceUrl = pin->ReadString();
    int count = pin->ReadU16();
    const char *pformat = (tagInfo.TagType != GFxTag_Import2) ? "  importAssets: SourceUrl = %s, count = %d\n"
                                                              : "  importAssets2: SourceUrl = %s, count = %d\n";
    p->LogParse(pformat, psourceUrl, count);
    if (tagInfo.TagType == GFxTag_Import2)
        p->ReadU16();

    GFxImportData *pimport = p->AllocMovieDefClass<GFxImportData>();
    pimport->Frame = p->GetLoadingFrame();
    pimport->SourceUrl = psourceUrl;

    for (int i = 0; i < count; i++)
    {
        UInt16 id = pin->ReadU16();
        char *psymbolName = pin->ReadString();
        p->LogParse("  import: id = %d, name = %s\n", id, psymbolName);
        GFxResourceHandle hres = p->GetLoadTaskData()->AddNewResourceHandle(GFxResourceId(id));
        pimport->AddSymbol(psymbolName, id, hres.GetBindIndex());
        GFREE(psymbolName);
    }

    p->AddImportData(pimport);
    GFREE(psourceUrl);

    GFxInitImportActions *ptag = p->AllocTag<GFxInitImportActions>();
    ptag->SetImportIndex(pimport->ImportIndex);
    p->AddInitAction(GFxResourceId(), ptag);
}

// FUNCTION: 0x00910180 GFxLoadProcess::ReadU8

// FUNCTION: 0x00910220 GFxLoadProcess::Tell

// FUNCTION: 0x009106D0 GFxCharacterDef::GetBoundsLocal
