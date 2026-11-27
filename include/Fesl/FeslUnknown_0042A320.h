#pragma once

namespace Fesl {

// Integer array passed in ECX by 0x0042FD90. The compiler-generated
// storage at 0x00430B70 uses three pointers before the inline elements.
class FeslUnknown_0042A320 {
public:
    int* FUN_0042A320(int count);  // 0x0042A320

private:
    int* first;
    int* last;
    int* end;
};

}
