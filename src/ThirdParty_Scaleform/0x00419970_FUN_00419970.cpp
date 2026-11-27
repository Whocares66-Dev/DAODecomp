// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GImage.h"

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
