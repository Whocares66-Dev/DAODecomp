// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <new>
#include "GFxLoader.h"
#include "gfx/GFxLoaderImpl.h"

// The exe exports the destructor; the header leaves it unmarked (dllexport on the virtual destructor changes
// the code of every unit that inlines it).
#pragma comment(linker, "/EXPORT:??1GFxLoader@@UAE@XZ")

// FUNCTION: 0x0090C320 GFxSharedState::`scalar deleting destructor'

// From src/ThirdParty_Scaleform/0x0090C400_GFxLoader_GFxLoader.cpp
// FUNCTION: 0x0090C400
GFxLoader::~GFxLoader()
{
    if (pImpl)
        pImpl->Release();
    if (pStrongResourceLib)
        pStrongResourceLib->Release();
}

// From src/ThirdParty_Scaleform/0x0090C440_FUN_0090C440.cpp
// The SDK's GFxLoaderImpl::CheckTagLoader is inlined here and its GetTagLoader
// is not (0x0090C340); the game's returns an int.
// FUNCTION: 0x0090C440 GFxLoader::CheckTagLoader
int GFxLoader::CheckTagLoader(int tagType) const
{
    if (pImpl != 0)
        return pImpl->CheckTagLoader(tagType);
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090C470_GFxLoader_CreateMovie.cpp
// FUNCTION: 0x0090C470
GFxMovieDef *GFxLoader::CreateMovie(const char *pfilename, UInt loadConstants)
{
    if (pfilename != 0 && *pfilename != 0 && pImpl != 0)
        return pImpl->CreateMovie(pfilename, loadConstants);
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090C7A0_GFxLoader_GFxLoader.cpp
// FUNCTION: 0x0090C7A0
GFxLoader::GFxLoader(const GPtr<GFxFileOpener> &fileOpener, const GPtr<GFxZlibSupport> &zlibSupport,
                     const GPtr<GFxJpegSupport> &jpegSupport)
{
    pStrongResourceLib = new GFxResourceLib;
    pImpl = new GFxLoaderImpl(pStrongResourceLib);
    if (pImpl)
    {
        SetFileOpener(fileOpener);
        SetParseControl(GPtr<GFxParseControl>(*new GFxParseControl));
        SetZlibSupport(zlibSupport);
        SetJpegSupport(jpegSupport);
    }
}

// FUNCTION: 0x009185E0
GFxSharedState *GFxLoader::GetSharedImpl() const
{
    return pImpl;
}

// FUNCTION: 0x0090C340 GFxLoaderImpl::GetTagLoader
