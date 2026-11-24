#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x004ACAC0
void __cdecl ECBase::ECDynArray<ECBase::ECString>::Reset(int first, void* vec)
{
    *(ECBase::ECDynArray<ECBase::ECString>*)vec = ECBase::ECDynArray<ECBase::ECString>(0);
}
