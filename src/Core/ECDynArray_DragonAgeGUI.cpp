#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"

using ECBase::ECDynArray;

// FUNCTION: 0x0060F0D0 ECBase::ECDynArray<int >::Back
template int &ECBase::ECDynArray<int>::Back();

extern __declspec(selectany) unsigned int &(ECDynArray<unsigned int>::*const g_chunkRecordAccessor)(unsigned int) =
    &ECDynArray<unsigned int>::operator[];
