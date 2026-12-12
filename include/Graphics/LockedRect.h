#pragma once
#include <d3d9.h>

namespace Graphics
{
class LockedRect : public D3DLOCKED_RECT
{
  public:
    LockedRect();
};
} // namespace Graphics
