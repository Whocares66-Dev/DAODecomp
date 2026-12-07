#pragma once

namespace Graphics
{
class LockedRect
{
  public:
    LockedRect();
    int pitch;  // +0x0
    char *bits; // +0x4
};
} // namespace Graphics
