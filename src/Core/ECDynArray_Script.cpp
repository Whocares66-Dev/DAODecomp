// Bucket A ECDynArray instantiations for Script/Resources (0x00A2DA80..0x00A2F130).

#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArrayOps.h"
#include "Resources.h"
#pragma hdrstop

using ECBase::ECString;

// FUNCTION: 0x00A2DA80 ECBase::ECDynArray<char >::At
template void *ECBase::ECDynArray<char>::At(unsigned int);

// the script string array's (ScriptArray::StringArray; ReadArrayElement's string case calls it)
// FUNCTION: 0x00A2DAB0 ECBase::ECDynArray<std::basic_string<wchar_t>*>::At
template void *ECBase::ECDynArray<ECBase::PoolString *>::At(unsigned int);

// FUNCTION: 0x00A2DAE0
template <> inline __declspec(noinline) void *ECBase::ECDynArray<ECBase::ECString *>::At(unsigned int index)
{
    if (index < size())
        return &ElementAt(index);
    return &s_default;
}
extern __declspec(selectany) void *(ECBase::ECDynArray<ECBase::ECString *>::*const g_emit_ECStringPtr_At)(
    unsigned int) = &ECBase::ECDynArray<ECBase::ECString *>::At;

// FUNCTION: 0x00A2E710
template <> inline __declspec(noinline) void ECBase::ECDynArray<ECString *>::DeleteAll(bool release)
{
    unsigned int count = size();
    for (unsigned int i = 0; i < count; ++i)
    {
        delete ElementAt(i);
    }
    if (release)
    {
        clear();
        std::vector<ECString *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}
extern __declspec(selectany) void (ECBase::ECDynArray<ECString *>::*const g_emit_ECStringPtr_DeleteAll)(bool) =
    &ECBase::ECDynArray<ECString *>::DeleteAll;

// FUNCTION: 0x00A2F130 ECBase::ECDynArray<Resources>::Clear
template void ECBase::ECDynArray<Resources>::Clear();
