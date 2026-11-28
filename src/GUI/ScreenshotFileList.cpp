#include "ScreenshotFileList.h"

// FUNCTION: 0x00624CD0 ScreenshotFileList::`default constructor closure'
template <unsigned int Count> static void InstantiateScreenshotFileLists()
{
    ScreenshotFileList lists[Count];
}

template void InstantiateScreenshotFileLists<5>();
