// Bucket B ECDynArray instantiations for Online/PRC/Messages (0x00474F50..0x004AA9A0).

#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECDynArrayOps.h"
#include "Achievement.h"
#include "AddInItem.h"
#include "AddInRecord.h"
#include "DADM/PacketBuffer.h"
#include "HttpManager.h"
#include "LockerDownloadRequest.h"
#include "Offer.h"
#include "Online/DatedRecord.h"
#include "PRCDownloadingContent.h"

class PRCOffer;

// FUNCTION: 0x00474F50 ECBase::ECDynArray<Online::DatedRecord>::GetCount
template unsigned int ECBase::ECDynArray<Online::DatedRecord>::GetCount();

// FUNCTION: 0x00474F80 ECBase::ECDynArray<Achievement >::GetCount
template unsigned int ECBase::ECDynArray<Achievement>::GetCount();

// FUNCTION: 0x00474FB0 ECBase::ECDynArray<AddInRecord >::GetCount
template unsigned int ECBase::ECDynArray<AddInRecord>::GetCount();

// FUNCTION: 0x00479910 ECBase::ECDynArray<OnlineRec24 >::GetCount
template unsigned int ECBase::ECDynArray<OnlineRec24>::GetCount();

// FUNCTION: 0x00479930 ECBase::ECDynArray<AddInItem >::GetCount
template unsigned int ECBase::ECDynArray<AddInItem>::GetCount();

// FUNCTION: 0x00492B80 ECBase::ECDynArray<LockerDownloadRequest >::RemoveAt
template void ECBase::ECDynArray<LockerDownloadRequest>::RemoveAt(unsigned int);

// FUNCTION: 0x00498490
template <> inline __declspec(noinline) void *ECBase::ECDynArray<Offer>::At(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &s_default;
}
extern __declspec(selectany) void *(ECBase::ECDynArray<Offer>::*const g_emit_Offer_At)(unsigned int) =
    &ECBase::ECDynArray<Offer>::At;

// FUNCTION: 0x004A25B0 ECBase::ECDynArray<AddInItem >::RemoveAt
template void ECBase::ECDynArray<AddInItem>::RemoveAt(unsigned int);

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

// FUNCTION: 0x004A9840 ECBase::ECDynArray<PRCDownloadingContent* >::At
template void *ECBase::ECDynArray<PRCDownloadingContent *>::At(unsigned int);

// FUNCTION: 0x004A9870 ECBase::ECDynArray<PRCOffer* >::At
template void *ECBase::ECDynArray<PRCOffer *>::At(unsigned int);

// FUNCTION: 0x004AA9A0
template <> inline __declspec(noinline) const void *ECBase::ECDynArray<AddInItem>::At(unsigned int index) const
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
extern __declspec(selectany) const void *(ECBase::ECDynArray<AddInItem>::*const g_emit_AddInItem_ConstAt)(
    unsigned int) const = &ECBase::ECDynArray<AddInItem>::At;
