// Bucket A ECDynArray instantiations for Core/Multithreading (0x004BC4E0..0x004E7850).

#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArrayOps.h"
#include "Multithreading/TaskQueue.h"

using ECBase::ECString;
using Multithreading::TaskQueue;

// FUNCTION: 0x004BC4E0 ECBase::ECDynArray<Multithreading::TaskQueue*>::Back
template TaskQueue *&ECBase::ECDynArray<TaskQueue *>::Back();

// FUNCTION: 0x004C5B30 ECBase::ECDynArray<ECString >::Contains
template bool ECBase::ECDynArray<ECString>::Contains(const ECString &);

// FUNCTION: 0x004E7850
template <> inline __declspec(noinline) void *ECBase::ECDynArray<void *>::At(unsigned int index)
{
    if (index < InlineSize())
        return &CheckedAt(index);
    return &s_default;
}
extern __declspec(selectany) void *(ECBase::ECDynArray<void *>::*const g_emit_VoidPtr_At)(unsigned int) =
    &ECBase::ECDynArray<void *>::At;
