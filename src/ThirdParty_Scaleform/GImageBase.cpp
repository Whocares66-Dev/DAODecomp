// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GImage.h"
#include <string.h>

// FUNCTION: 0x00419310
UInt GSTDCALL GImageBase::GetBytesPerPixel(ImageFormat format)
{
    switch (format) {
    case 8:
    case 9:
    case 100:
        return 1;
    case 1:
        return 4;
    case 2:
        return 3;
    default:
        return 0;
    }
}

// Computes the byte size of a mipmap level for the given image format and dimensions.
// FUNCTION: 0x00419970
UInt GImageBase::GetMipMapLevelSize(ImageFormat formatArg, UInt wArg, UInt hArg)
{
    UInt levelSizeVar;
    if (formatArg == Image_DXT1)
        levelSizeVar = GTL::gmax(1u, (wArg + 3) / 4) * GTL::gmax(1u, (hArg + 3) / 4) * 8;
    else if (formatArg >= Image_DXT3 && formatArg <= Image_DXT5)
        levelSizeVar = GTL::gmax(1u, (wArg + 3) / 4) * GTL::gmax(1u, (hArg + 3) / 4) * 16;
    else
        levelSizeVar = GetPitch(formatArg, wArg) * hArg;
    return levelSizeVar;
}


// FUNCTION: 0x00419D50
GImageBase::GImageBase(const GImageBase& src)
{
    if (src.pData)
    {
        pData = (UByte*)GMemory::Alloc(src.DataSize);
        if (pData)
        {
            DataSize = src.DataSize;
            Format = src.Format;
            Width = src.Width;
            Height = src.Height;
            Pitch = src.Pitch;
            MipMapCount = src.MipMapCount;
            ColorMap = src.ColorMap;
            memcpy(pData, src.pData, src.DataSize);
            return;
        }
    }
    Format = Image_None;
    Pitch = 0;
    Height = 0;
    Width = 0;
    pData = 0;
    DataSize = 0;
    MipMapCount = 1;
    ColorMap.clear();
}
