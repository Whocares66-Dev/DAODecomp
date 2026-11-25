#include "ECBase/ECDynArray.h"
struct Offer { int pad[0x5d]; };
extern "C" void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x00498490
void* ECBase::ECDynArray<Offer>::At(unsigned int index) {
    if (index < size()) return &(*this)[index];
    return &s_default;
}

