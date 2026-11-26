// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxTagLoaders.h"
#include "gfx/GImage.h"

void FUN_00911C10(GImage* pimage);

// FUNCTION: 0x00912110
void GSTDCALL GFx_DefineBitsLossless2Loader(GFxLoadProcess* p, const GFxTagInfo& tagInfo)
{
    UInt16 bitmapCharacterId = p->ReadU16();
    UByte bitmapFormat = p->ReadU8();
    UInt16 width = p->ReadU16();
    UInt16 height = p->ReadU16();

    p->LogParse("  DefBitsLossless2: tagInfo.TagType = %d, id = %d, fmt = %d, w = %d, h = %d\n",
                tagInfo.TagType, bitmapCharacterId, bitmapFormat, width, height);

    GFxZlibSupport* pzlib = p->GetLoadStates()->GetZlibSupport();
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
            UByte* buffer = (UByte*)GALLOC(bufferBytes);

            pzlib->InflateWrapper(p->GetStream(), buffer, bufferBytes);

            UByte* colorTable = buffer;
            for (int j = 0; j < height; j++)
            {
                UByte* imageInRow = buffer + colorTableSize * 3 + j * pitch;
                UByte* imageOutRow = pimage->GetScanline(j);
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
            UByte* buffer = (UByte*)GALLOC(bufferBytes);

            pzlib->InflateWrapper(p->GetStream(), buffer, bufferBytes);

            for (int j = 0; j < height; j++)
            {
                UByte* imageInRow = buffer + j * pitch;
                UByte* imageOutRow = pimage->GetScanline(j);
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
            UByte* buffer = (UByte*)GALLOC(bufferBytes);

            pzlib->InflateWrapper(p->GetStream(), buffer, bufferBytes);

            UByte* imageInRow = buffer;
            for (int j = 0; j < height; j++, imageInRow += pitch)
            {
                UByte* imageOutRow = pimage->GetScanline(j);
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
            UByte* buffer = (UByte*)GALLOC(bufferBytes);

            pzlib->InflateWrapper(p->GetStream(), buffer, bufferBytes);

            UByte* colorTable = buffer;
            for (int j = 0; j < height; j++)
            {
                UByte* imageInRow = buffer + colorTableSize * 4 + j * pitch;
                UByte* imageOutRow = pimage->GetScanline(j);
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
            UByte* buffer = (UByte*)GALLOC(bufferBytes);

            pzlib->InflateWrapper(p->GetStream(), buffer, bufferBytes);

            for (int j = 0; j < height; j++)
            {
                UByte* imageInRow = buffer + j * pitch;
                UByte* imageOutRow = pimage->GetScanline(j);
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
                UByte* imageOutRow = pimage->GetScanline(j);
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

            FUN_00911C10(pimage);
        }
    }

    p->AddImageResource(GFxResourceId(bitmapCharacterId), pimage);
}
