#include "ECBase/ECDynArray.h"
struct ECElem12 {
    int pad[3];
};

extern "C" void __cdecl _invalid_parameter_noinfo();



extern int g_nullMapTrailPoint;

// FUNCTION: 0x0080D430
void* ECBase::ECDynArray<ECElem12>::At(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &g_nullMapTrailPoint;
}
