#include "gfx/GImage.h"
#include "GFxJpegSupport.h"
#include "gfx/GJPEGUtil.h"
#include "GJPEGSystem_jpeglib.h"

// The jpeglib-based system this state installs.
GJPEGSystem_jpeglib g_jpegSystemInstance; // the JPEG system GFxJpegSupport installs

// FUNCTION: 0x00510E80
GFxJpegSupport::GFxJpegSupport()
{
    GJPEGSystem::SetSystem(&g_jpegSystemInstance);
}

// FUNCTION: 0x0090CB00
GImage *GFxJpegSupport::ReadJpeg(GFile *pin)
{
    return GImage::ReadJpeg(pin);
}

// Forwards SWF JPEG2 header-only decoder creation to
// GJPEGInput::CreateSwfJpeg2HeaderOnly.
// FUNCTION: 0x0090CB10
GJPEGInput *GFxJpegSupport::CreateSwfJpeg2HeaderOnly(GFile *pin)
{
    return GJPEGInput::CreateSwfJpeg2HeaderOnly(pin);
}

// FUNCTION: 0x0090CB20
GImage *GFxJpegSupport::ReadSwfJpeg2WithTables(GJPEGInput *jpeg)
{
    if (!jpeg || jpeg->IsErrorOccurred())
        return 0;
    jpeg->StartImage();
    GImage *image = GImage::Create(GImageBase::Image_RGB_888, jpeg->GetWidth(), jpeg->GetHeight());
    if (image)
    {
        for (UInt y = 0; y < jpeg->GetHeight(); ++y)
        {
            if (!jpeg->ReadScanline(image->GetScanline(y)))
            {
                image->Release();
                image = 0;
                break;
            }
        }
    }
    jpeg->FinishImage();
    return image;
}

// FUNCTION: 0x0090CBE0
GImage *GFxJpegSupport::ReadSwfJpeg2(GFile *input)
{
    GJPEGInput *jpeg = CreateSwfJpeg2HeaderOnly(input);
    if (!jpeg)
        return 0;
    GImage *result = jpeg->IsErrorOccurred() ? 0 : ReadSwfJpeg2WithTables(jpeg);
    delete jpeg;
    return result;
}

// FUNCTION: 0x0090CC40
GImage *GFxJpegSupport::ReadSwfJpeg3(GFile *input)
{
    GJPEGInput *reader = CreateSwfJpeg2HeaderOnly(input);
    if (!reader)
        return 0;

    GImage *image = 0;
    if (!reader->IsErrorOccurred() && reader->StartImage())
    {
        image = GImage::Create(GImageBase::Image_ARGB_8888, reader->GetWidth(), reader->GetHeight());
        if (image)
        {
            unsigned width = image->Width;
            UByte *row = static_cast<UByte *>(GMemory::Alloc(width * 3));
            for (unsigned y = 0; y < reader->GetHeight(); ++y)
            {
                if (!reader->ReadScanline(row))
                {
                    image->Release();
                    image = 0;
                    break;
                }
                UByte *dst = image->GetScanline(y);
                UByte *src = row;
                for (unsigned x = 0; x < width; ++x)
                {
                    dst[x * 4] = src[x * 3];
                    dst[x * 4 + 1] = src[x * 3 + 1];
                    dst[x * 4 + 2] = src[x * 3 + 2];
                    dst[x * 4 + 3] = 255;
                }
            }
            GMemory::Free(row);
        }
        reader->FinishImage();
    }
    delete reader;
    return image;
}
