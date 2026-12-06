#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECDynArrayOps.h"
#include "AddInItem.h"
#include "PRCDownloadingContent.h"

class PRCInstalledContent;
class PRCOffer;

// FUNCTION: 0x004A9810 ECBase::ECDynArray<PRCInstalledContent*>::At
template void *ECBase::ECDynArray<PRCInstalledContent *>::At(unsigned int);

// FUNCTION: 0x004A9840 ECBase::ECDynArray<PRCDownloadingContent* >::At
template void *ECBase::ECDynArray<PRCDownloadingContent *>::At(unsigned int);

// FUNCTION: 0x004A9870 ECBase::ECDynArray<PRCOffer* >::At
template void *ECBase::ECDynArray<PRCOffer *>::At(unsigned int);

// FUNCTION: 0x004AA9A0
template <> __declspec(noinline) const void *ECBase::ECDynArray<AddInItem>::At(unsigned int index) const
{
    const AddInItem *result;
    if (index < InlineSize())
    {
        if (!(index < InlineSize()))
            _invalid_parameter_noinfo();
        result = this->_Myfirst + index;
    }
    else
    {
        result = &s_default;
    }
    return result;
}
