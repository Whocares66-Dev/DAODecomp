#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

template <> ECBase::ECString *ECBase::ECDynArray<ECBase::ECString *>::s_default2 = 0; // 0x00C4BE48

// FUNCTION: 0x00A2DAE0
template <> void *ECBase::ECDynArray<ECBase::ECString *>::At(unsigned int index)
{
    if (index < size())
        return &ElementAt(index);
    return &s_default2;
}
