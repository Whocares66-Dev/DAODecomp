#include "ECBase/ECDynArray.h"
struct ECElem12 {
    int pad[3];
};

extern "C" void __cdecl _invalid_parameter_noinfo();



extern int DAT_00C4C0C4;

// FUNCTION: 0x00A47520
void* ECBase::ECDynArray<ECElem12>::At(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &DAT_00C4C0C4;
}
