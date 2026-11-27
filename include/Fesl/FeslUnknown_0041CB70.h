#pragma once

namespace Fesl {

// Abstract base of Allocator, vftable 0x00AE1770. The destructor is the only
// concrete slot.
class FeslUnknown_0041CB70 {
public:
  virtual ~FeslUnknown_0041CB70(); // 0x0041CB70 (scalar deleting)
  virtual void vf01_00837BF0(void *(__cdecl *allocFn)(unsigned size,
                                                      const char *what,
                                                      int flags)) = 0;
  virtual void vf02_0041CD70(void(__cdecl *freeFn)(void *p, int flags)) = 0;
  virtual int vf03_004137B0() = 0;
  virtual int vf04_004137B0() = 0;
  virtual void vf05_00455850(int) = 0;
  virtual void vf06_00455850(int) = 0;
};

typedef char
    FeslUnknown_0041CB70_size[sizeof(FeslUnknown_0041CB70) == 4 ? 1 : -1];

} // namespace Fesl
