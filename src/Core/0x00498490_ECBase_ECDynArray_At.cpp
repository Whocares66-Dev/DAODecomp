#include "Offer.h"
#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x00498490
void* ECBase::ECDynArray<Offer>::At(unsigned int index) {
    if (index < size()) return &(*this)[index];
    return &s_default;
}

