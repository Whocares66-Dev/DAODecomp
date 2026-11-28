#pragma once

namespace Fesl
{

// The array created by 0x00435990 and 0x00436160 occupies 0x10 bytes.
// Both sites construct its allocator at +0x0C before reserving space.
class FeslUnknown_00434E40
{
  public:
    void FUN_00434E40(unsigned count);                  // 0x00434E40
    void FUN_00434ED0(int *position, const int &value); // 0x00434ED0

  private:
    struct Allocator
    {
        void *FUN_0041CE80(unsigned bytes, int flags); // 0x0041CE80
        void FUN_0041CEC0(void *memory, int bytes);    // 0x0041CEC0
    };

    int *first;
    int *last;
    int *end;
    Allocator allocator;
};

typedef char FeslUnknown_00434E40_size[sizeof(FeslUnknown_00434E40) == 0x10 ? 1 : -1];

} // namespace Fesl
