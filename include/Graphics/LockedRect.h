#pragma once

namespace Graphics
{
class LockedRect
{
  public:
    LockedRect();
    int pitch;  // +0x0
    void *bits; // +0x4
};
} // namespace Graphics
