// Bucket B ECDynArray instantiations for Online/PRC/Messages (0x00474F50..0x004AA9A0).

#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECDynArrayOps.h"
#include "Achievement.h"
#include "AddInItem.h"
#include "AddInRecord.h"
#include "DADM/PacketBuffer.h"
#include "HttpManager.h"
#include "LockerUploadRequest.h"
#include "LockerDownloadRequest.h"
#include "Offer.h"
#include "Online/DatedRecord.h"
#include "PRCDownloadingContent.h"

class PRCInstalledContent;
class PRCOffer;

// FUNCTION: 0x004780F0 ECBase::ECDynArray<OnlineRec24>::At
template void *ECBase::ECDynArray<OnlineRec24>::At(unsigned int);

// FUNCTION: 0x00478140 ECBase::ECDynArray<AddInItem>::At
template void *ECBase::ECDynArray<AddInItem>::At(unsigned int);

// FUNCTION: 0x00492AC0 ECBase::ECDynArray<LockerUploadRequest>::RemoveAt
template void ECBase::ECDynArray<LockerUploadRequest>::RemoveAt(unsigned int);

// FUNCTION: 0x00492B80 ECBase::ECDynArray<LockerDownloadRequest >::RemoveAt
template void ECBase::ECDynArray<LockerDownloadRequest>::RemoveAt(unsigned int);

// FUNCTION: 0x00498440 ECBase::ECDynArray<Offer>::At
template const void *ECBase::ECDynArray<Offer>::At(unsigned int) const;

// FUNCTION: 0x00498490
template <> __declspec(noinline) void *ECBase::ECDynArray<Offer>::At(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &s_default;
}

// FUNCTION: 0x004A6790
template <> void ECBase::ECDynArray<DADM::MessageEntry *>::Clear(bool release)
{
    unsigned int count = size();
    for (unsigned int i = 0; i < count; ++i)
    {
        delete ElementAt(i);
    }
    if (release)
    {
        erase(begin(), end());
        std::vector<DADM::MessageEntry *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}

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
