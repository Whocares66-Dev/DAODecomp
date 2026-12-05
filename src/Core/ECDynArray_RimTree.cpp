// Bucket A ECDynArray instantiation for RIMTree (0x00A59860).

#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECDynArrayOps.h"
#include "RIMTreeManager.h"

// FUNCTION: 0x00A59860
template <> inline __declspec(noinline) void ECBase::ECDynArray<RIMTree *>::DeleteAll(bool release)
{
    unsigned int count = size();
    for (unsigned int i = 0; i < count; ++i)
    {
        delete ElementAt(i);
    }
    if (release)
    {
        clear();
        std::vector<RIMTree *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}
extern __declspec(selectany) void (ECBase::ECDynArray<RIMTree *>::*const g_emit_RIMTreePtr_DeleteAll)(bool) =
    &ECBase::ECDynArray<RIMTree *>::DeleteAll;
