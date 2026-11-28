#pragma once

namespace Graphics
{
class LockedRect
{
  public:
    LockedRect();
    int pitch;  // +0x0 own, 7 files; also: unsigned int pitch (used, 1 files)
    void *bits; // +0x4 own, 7 files; also: void * bits (used, 1 files)
};
} // namespace Graphics
