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
#include "gfx/GImage.h"
#include "gfx/GTLTypes.h"
#include <string.h>

#include "gfx/GFxButton.h"
#include "gfx/GFxMorphCharacter.h"
#include "gfx/GFxText.h"

extern const char *PTR_DAT_00B499E4[];

// Both executable tags share this inline virtual dispatcher.
// FUNCTION: 0x009102C0 GFxRemoveObject2::ExecuteState
#pragma inline_depth(0)
void EmitRemoveObject2ExecuteState(GFxRemoveObject2 *tag, GFxSprite *sprite)
{
    tag->GFxRemoveObject2::ExecuteState(sprite);
}
#pragma inline_depth()

// FUNCTION: 0x009102F0
void GSTDCALL GFx_FrameLabelLoader(GFxLoadProcess *load, const GFxTagInfo &)
{
    char *label = load->GetStream()->ReadString();
    load->AddFrameName(label, load->GetLog());
    GFREE(label);
}

#include "gfx/GFxImageResource.h"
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

// FUNCTION: 0x00910700
void GSTDCALL GFx_JpegTablesLoader(GFxLoadProcess *load, const GFxTagInfo &tag)
{
    GFxJpegSupport *jpeg = static_cast<GFxJpegSupport *>(load->GetLoadStates()->unk2C.GetPtr());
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
    GFxJpegSupport *jpeg = static_cast<GFxJpegSupport *>(p->GetLoadStates()->unk2C.GetPtr());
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
    GFxJpegSupport *jpeg = static_cast<GFxJpegSupport *>(p->GetLoadStates()->unk2C.GetPtr());
    GImage *image = 0;
    if (!jpeg)
        p->LogError("Error: Jpeg system is not installed - can't load jpeg image data\n");
    else
        image = jpeg->ReadSwfJpeg2(p->GetStream()->GetUnderlyingFile());
    p->AddImageResource(GFxResourceId(id), image);
    if (image)
        image->Release();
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

extern UInt16 DAT_00c16f20[256];

static inline void UndoAlphaChannel(UByte *pixel, UByte alpha)
{
    UInt inv = DAT_00c16f20[alpha];
    pixel[0] = UByte((inv * ((pixel[0] <= alpha) ? pixel[0] : alpha)) >> 8);
    pixel[1] = UByte((inv * ((pixel[1] <= alpha) ? pixel[1] : alpha)) >> 8);
    pixel[2] = UByte((inv * ((pixel[2] <= alpha) ? pixel[2] : alpha)) >> 8);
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
            static_cast<GFxButtonCharacterDef *>(resource)->SetScale9Grid(rect);
        else if ((resource->GetResourceTypeCode() & 0xff00) == 0x8100)
            static_cast<GFxSpriteDef *>(resource)->SetScale9Grid(rect);
    }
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

void GFx_UndoAlphaPremultiply(GImage *pimage);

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
        GFxJpegSupport *jpeg = static_cast<GFxJpegSupport *>(p->GetLoadStates()->unk2C.GetPtr());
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

// FUNCTION: 0x00923DB0
void GSTDCALL GFx_CSMTextSettings(GFxLoadProcess *load, const GFxTagInfo &)
{
    GFxStream *stream = load->GetStream();
    UInt16 id = stream->ReadU16();
    stream = load->GetStream();
    volatile UInt flags = stream->ReadUInt(2);
    UInt grid = stream->ReadUInt(3);
    Float thickness = stream->ReadFloat();
    Float sharpness = stream->ReadFloat();
    if (stream->IsVerboseParse())
    {
        load->LogParse("CSMTextSettings, id = %d\n", id);
        load->LogParse("  FlagType = %s, GridFit = %s\n", const_cast<const UInt &>(flags) == 0 ? "System" : "Internal",
                       PTR_DAT_00B499E4[grid]);
        load->LogParse("  Thinkness = %f, Sharpnesss = %f\n", thickness, sharpness);
    }

    GFxResourceHandle handle;
    if (load->GetResourceHandle(&handle, GFxResourceId(id)))
    {
        GFxResource *resource = handle.GetResourcePtr();
        if (!resource)
            return;
        if ((resource->GetResourceTypeCode() & 0xff00) == 0x8300)
            static_cast<GFxEditTextCharacterDef *>(resource)->SetAAForReadability();
        else if ((resource->GetResourceTypeCode() & 0xff00) == 0x8200)
            static_cast<GFxStaticTextCharacterDef *>(resource)->SetAAForReadability();
    }
}

// FUNCTION: 0x00924A40
void GSTDCALL GFx_DefineEditTextLoader(GFxLoadProcess *load, const GFxTagInfo &tag)
{
    UInt16 id = load->ReadU16();
    GFxEditTextCharacterDef *definition = new GFxEditTextCharacterDef;
    load->LogParse("EditTextChar, id = %d\n", id);
    definition->Read(load, tag.TagType);
    load->AddResource(GFxResourceId(id), definition);
    if (definition)
        definition->Release();
}

// These loaders have matched implementations under their executable addresses.
void GSTDCALL FUN_009117E0(GFxLoadProcess *, const GFxTagInfo &); // DefineShape
void GSTDCALL FUN_00911B20(GFxLoadProcess *,
                           const GFxTagInfo &); // RemoveObject
void GSTDCALL FUN_00911A00(GFxLoadProcess *,
                           const GFxTagInfo &);                   // SetBackgroundColor
void GSTDCALL FUN_00910A50(GFxLoadProcess *, const GFxTagInfo &); // DefineFont
void GSTDCALL FUN_00944330(GFxLoadProcess *, const GFxTagInfo &); // DefineText
void GSTDCALL FUN_00912FD0(GFxLoadProcess *,
                           const GFxTagInfo &); // ImportAssets

// The same empty loader handles End, Protect and ExporterInfo.
// FUNCTION: 0x00738C90
void GSTDCALL GFx_NullLoader(GFxLoadProcess *, const GFxTagInfo &)
{
}

// 0x00C16DB0. Null slots reach the caller's unhandled-tag path.
GFx_TagLoaderFunction GFx_SWF_TagLoaderTable[GFxTag_SWF_TagTableEnd] = {
    GFx_NullLoader,                // 0 End
    0,                             // 1 EndFrame
    FUN_009117E0,                  // 2 DefineShape
    0,                             // 3
    GFx_PlaceObject2Loader,        // 4 PlaceObject
    FUN_00911B20,                  // 5 RemoveObject
    GFx_DefineBitsJpegLoader,      // 6 DefineBitsJpeg
    GFx_ButtonCharacterLoader,     // 7 ButtonCharacter
    GFx_JpegTablesLoader,          // 8 JpegTables
    FUN_00911A00,                  // 9 SetBackgroundColor
    FUN_00910A50,                  // 10 DefineFont
    FUN_00944330,                  // 11 DefineText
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
    FUN_009117E0,                  // 22 DefineShape2
    0,                             // 23
    GFx_NullLoader,                // 24 Protect
    0,                             // 25
    GFx_PlaceObject2Loader,        // 26 PlaceObject2
    0,                             // 27
    FUN_00911B20,                  // 28 RemoveObject2
    0,                             // 29
    0,                             // 30
    0,                             // 31
    FUN_009117E0,                  // 32 DefineShape3
    FUN_00944330,                  // 33 DefineText2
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
    FUN_00910A50,                  // 48 DefineFont2
    0,                             // 49
    0,                             // 50
    0,                             // 51
    0,                             // 52
    0,                             // 53
    0,                             // 54
    0,                             // 55
    GFx_ExportLoader,              // 56 Export
    FUN_00912FD0,                  // 57 Import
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
    FUN_00912FD0,                  // 71 Import2
    0,                             // 72
    0,                             // 73
    GFx_CSMTextSettings,           // 74 CSMTextSettings
    FUN_00910A50,                  // 75 DefineFont3
    0,                             // 76
    GFx_MetadataLoader,            // 77 Metadata
    GFx_Scale9GridLoader,          // 78 DefineScale9Grid
    0,                             // 79
    0,                             // 80
    0,                             // 81
    0,                             // 82
    FUN_009117E0,                  // 83 DefineShape4
    GFx_DefineShapeMorphLoader,    // 84 DefineShapeMorph2
};

// 0x00C16F04, indexed from GFxTag_GFX_TagTableBegin.
GFx_TagLoaderFunction GFx_GFX_TagLoaderTable[] = {
    GFx_NullLoader,                        // 1000 ExporterInfo
    GFx_DefineExternalImageLoader,         // 1001 DefineExternalImage
    GFx_FontTextureInfoLoader,             // 1002 FontTextureInfo
    GFx_DefineExternalGradientImageLoader, // 1003 DefineExternalGradient
    GFx_DefineGradientMapLoader,           // 1004 DefineGradientMap
    FUN_00910A50,                          // 1005 DefineCompactedFont
};
