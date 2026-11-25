// ECDynArray<unsigned int>::Reset: assigns an empty array (the count constructor 0x0040D610 with 0, then operator=
// 0x00541980) to the array passed second, as the <ECBase::ECString> copy 0x004ACAC0.
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x004ACB30 ECBase::ECDynArray<unsigned int>::Reset
template<> void __cdecl ECBase::ECDynArray<unsigned int>::Reset(int first, void* vec)
{
    *(ECBase::ECDynArray<unsigned int>*)vec = ECBase::ECDynArray<unsigned int>(0);
}
