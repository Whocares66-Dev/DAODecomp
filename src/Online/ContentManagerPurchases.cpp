#include "ContentManager.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "AddInItem.h"

template <> void *ECBase::ECDynArray<AddInItem>::At(unsigned int);
template <> unsigned int ECBase::ECDynArray<AddInItem>::GetCount();

// FUNCTION: 0x004AAAB0
void ContentManager::RefreshPurchaseOffer()
{
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
        OfferManager *manager = online->offerMgr;
        if (manager != 0)
        {
            ECBase::ECDynArray<AddInItem> *items = manager->GetAddInItems();
            if (items != 0)
            {
                unsigned int index = 0;
                if (items->GetCount() > 0)
                {
                    ECBase::ECString *key = field_0xDC.GetValueAddress();

                    do
                    {
                        if (!(*items)[index].w38.operator==(*key))
                        {
                            ++index;
                            continue;
                        }
                        else
                        {
                            field_0x104.Set(static_cast<AddInItem *>(items->At(index))->w00);
                            field_0x12C.Set(static_cast<AddInItem *>(items->At(index))->w118);
                            field_0x154.Set(static_cast<AddInItem *>(items->At(index))->w1c);
                            return;
                        }
                    } while (index < items->GetCount());
                }
            }
        }
    }
    field_0xDC.Set(L"");
    field_0x104.Set(L"");
    field_0x12C.Set(L"");
    field_0x154.Set(L"");
}
