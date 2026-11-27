#pragma once
#include <windows.h>

namespace Graphics {
class SwapChain {
public:
  virtual ~SwapChain();
  virtual bool PresentSurfaceRect(int left, int right, int top, int bottom,
                                  HWND hwndOverride) = 0;
  virtual bool Present() = 0;
  virtual bool BindSwapSurface() = 0;
  virtual void SaveToFile() = 0;
};
} // namespace Graphics
