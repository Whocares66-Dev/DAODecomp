#include "ContentManager.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "EclipseGame.h"
#include "AddInsManager.h"
#include "PRCOffer.h"
#include "AddInItem.h"
#include "AddInRecord.h"
#include <vector>

using ECBase::ECDynArray;
using ECBase::ECString;

template <> ECBase::ECDynArray<unsigned>::ECDynArray(unsigned);
template <> void *ECBase::ECDynArray<AddInItem>::At(unsigned);
template <> void std::vector<unsigned>::_Tidy() throw();
template <> std::vector<unsigned>::iterator std::vector<unsigned>::insert(iterator, const unsigned &);

static __forceinline bool HasRegionalOffer(DADM *dadm, const ECString &region, const ECString &content)
{
    // Both callers pass the embedded DADM in ECX and two string addresses on the stack.
    typedef bool(__thiscall * HasOfferFn)(DADM *, const ECString &, const ECString &);
    return reinterpret_cast<HasOfferFn>(&OfferManager::HasOffer)(dadm, region, content);
}

template <> inline __declspec(noinline) unsigned ECBase::ECDynArray<AddInRecord>::GetCount()
{
    return size();
}

template <> inline __declspec(noinline) ECBase::ECString *SmartData::Attribute<ECBase::ECString>::GetValueAddress()
{
    return &this->value;
}

template <> __forceinline ECBase::ECDynArray<unsigned>::~ECDynArray()
{
}

// FUNCTION: 0x004B10A0
int ContentManager::ValidatePurchase()
{
    ClearPurchaseList();
    if (!EclipseGame::Get() || !EclipseGame::Get()->GetOnlineFeatures()->offerMgr)
        return 7;
    if (!EclipseGame::Get()->GetOnlineFeatures()->storeAvailable)
        return 1;
    if (field_0x18C.Get() != -3 && field_0x18C.Get() < 0)
        return 6;
    OfferManager *offerManager = EclipseGame::Get()->GetOnlineFeatures()->offerMgr;
    ECDynArray<AddInItem> *items = offerManager->GetAddInItems();
    if (!items || items->GetCount() <= 0u)
        return 7;
    AddInsManager *addIns = EclipseGame::Get()->GetAddInManager();
    ECDynArray<unsigned> productIds(0);
    __declspec(align(8)) AddInItem item;
    bool foundItem = false;
    for (unsigned i = 0; i < items->GetCount(); ++i)
    {
        if (static_cast<AddInItem *>(items->At(i))->w38 == *field_0xDC.GetValueAddress())
        {
            item = items->At(i);
            foundItem = true;
            break;
        }
    }
    if (!foundItem)
        return 4;
    ECDynArray<PRCItem> &contents = item.v1c0;
    int contentCount = contents.InlineSize();
    for (int i = 0; i < contentCount; ++i)
    {
        if (FindDownloadingContent(&contents[i].name) != -1)
            return 8;
    }
    unsigned itemIndex;
    bool missing = false;
    bool unavailable = false;
    bool allOwned = true;
    for (itemIndex = 0; itemIndex < contents.InlineSize(); ++itemIndex)
    {
        if (EclipseGame::Get())
        {
            OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
            DADM *downloadManager = &features->dadm;
            if (downloadManager)
            {
                bool missingOffer;
                {
                    ECString region(L"dragonage_na");
                    missingOffer = !HasRegionalOffer(downloadManager, region, contents[itemIndex].name);
                }
                if (missingOffer)
                {
                    allOwned = false;
                    break;
                }
            }
        }
        for (unsigned j = 0; j < addIns->GetCount(); ++j)
        {
            if (contents[itemIndex].name.EqualsNoCase(&(*addIns)[j].w1c))
            {
                if (!(*addIns)[j].field15d)
                    missing = true;
                if (!(*addIns)[j].b175 || !(*addIns)[j].b176)
                    unavailable = true;
            }
        }
    }
    if (allOwned)
    {
        if (missing)
            return 9;
        if (unavailable)
            return 11;
        return 5;
    }
    ECDynArray<PRCOffer *> &offers = *field_0xC0.GetValueAddress();
    bool selected = false;
    for (unsigned i = 0; i < offers.size(); ++i)
    {
        if (offers[i]->a0D0 == field_0xDC)
        {
            selected = true;
            break;
        }
    }
    if (!selected)
        return 10;
    productIds.push_back(reinterpret_cast<const unsigned &>(contents[0].id));
    int price = item.price;
    ECDynArray<PrereqItem> &prerequisites = item.v1b0;
    for (itemIndex = 0; itemIndex < prerequisites.InlineSize(); ++itemIndex)
    {
        bool installed = false;
        for (unsigned j = 0; j < addIns->GetCount(); ++j)
        {
            if (prerequisites[itemIndex].w00 == (*addIns)[j].w1c)
            {
                installed = true;
                break;
            }
        }
        if (!installed && EclipseGame::Get())
        {
            OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
            DADM *downloadManager = &features->dadm;
            if (downloadManager && HasRegionalOffer(downloadManager, L"dragonage_na", prerequisites[itemIndex].w00))
                installed = true;
        }
        if (!installed)
            productIds.push_back(reinterpret_cast<const unsigned &>(prerequisites[itemIndex].unk1c));
    }
    if (!productIds.empty())
    {
        ClearPurchaseList();
        for (unsigned i = 0; i < productIds.size(); ++i)
        {
            unsigned &id = productIds[i];
            if (field_0x1F0.IndexOf(id) == -1)
                field_0x1F0.push_back(id);
        }
        field_0x19C.Set(price);
        return 0;
    }
    return 7;
}
