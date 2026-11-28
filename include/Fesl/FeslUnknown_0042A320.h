#pragma once

namespace Fesl
{

// Integer array passed in ECX by 0x0042FD90. The compiler-generated
// storage at 0x00430B70 uses three pointers before the inline elements.
class FeslUnknown_0042A320
{
  public:
    int *FUN_0042A320(int count); // 0x0042A320

    void FUN_0042FD90(int *position, const int &value); // 0x0042FD90

  private:
    void FUN_004215A0(int *storage, int capacity); // 0x004215A0

    int *first;
    int *last;
    int *end;
};

} // namespace Fesl
