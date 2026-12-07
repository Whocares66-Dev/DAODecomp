#pragma once
#include <windows.h>
#include "Graphics/Rect.h"

namespace ECFileAccess
{
class ImageTextInfo;
}

namespace Graphics
{
class SwapChain
{
  public:
    virtual ~SwapChain();
    virtual bool PresentSurfaceRect(ECFileAccess::ImageTextInfo * left, ECFileAccess::ImageTextInfo * right, ECFileAccess::ImageTextInfo * top, ECFileAccess::ImageTextInfo * bottom, HWND hwndOverride) = 0;
    virtual bool Present() = 0;
    virtual bool BindSwapSurface() = 0;
    virtual void SaveToFile(const wchar_t *path, int format, int mode, Rect rect, ECFileAccess::ImageTextInfo *info,
                            bool asynchronous, int deviceFormat) = 0;
};
} // namespace Graphics
