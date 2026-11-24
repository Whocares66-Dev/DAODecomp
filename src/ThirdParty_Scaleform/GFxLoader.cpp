// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <new>
#include "../../include/GFxLoader.h"

unsigned char FUN_0090C340(unsigned int value, unsigned int* outValue);

// From src/ThirdParty_Scaleform/0x0090C400_GFxLoader_GFxLoader.cpp
// FUNCTION: 0x0090C400
GFxLoader::~GFxLoader() {
    if (pImpl) pImpl->Release();
    if (pStrongResourceLib) pStrongResourceLib->Release();
}

// From src/ThirdParty_Scaleform/0x0090C440_FUN_0090C440.cpp
// FUNCTION: 0x0090C440 GFxLoader::CheckTagLoader
int GFxLoader::CheckTagLoader(int tagType) const
{
    if (pImpl != 0)
        return FUN_0090C340(tagType, (unsigned*)&tagType);
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090C470_GFxLoader_CreateMovie.cpp
// FUNCTION: 0x0090C470
int GFxLoader::CreateMovie(const char* pfilename, unsigned loadConstants) {
    if (pfilename != 0 && *pfilename != 0 && pImpl != 0)
        return pImpl->FUN_00915070(pfilename, loadConstants);
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090C7A0_GFxLoader_GFxLoader.cpp
// FUNCTION: 0x0090C7A0
GFxLoader::GFxLoader(const GPtr<GFxFileOpener>& fileOpener, const GPtr<GFxZlibSupport>& zlibSupport,
                     const GPtr<GFxJpegSupport>& jpegSupport) {
    pStrongResourceLib = new GFxResourceLib;
    pImpl = new GFxLoaderImpl((Param*)pStrongResourceLib);
    if (pImpl) {
        SetFileOpener(fileOpener);
        SetParseControl(GPtr<GFxParseControl>(*new GFxParseControl));
        SetZlibSupport(zlibSupport);
        SetJpegSupport(jpegSupport);
    }
}

// FUNCTION: 0x0090C320 GFxSharedState::`scalar deleting destructor'
