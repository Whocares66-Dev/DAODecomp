#include "ContentManager.h"
#include "PRCOffer.h"
#include "AddInItem.h"
#include "AddInRecord.h"
#include "AddInsManager.h"
#include "OfferManager.h"
#include "OnlineFeatures.h"
#include "EclipseGame.h"
#include "Stub.h"

template<> std::vector<PRCOffer*>::iterator std::vector<PRCOffer*>::insert(
    std::vector<PRCOffer*>::iterator, PRCOffer* const&);

// FUNCTION: 0x004AFAE0
void ContentManager::UpdateOfferList()
{
    bool added = false;
    bool removed = false;
    AddInsManager* records = EclipseGame::Get()->GetAddInManager();
    AttrOffer* offersAttr = &field_0xC0;
    ECBase::ECDynArray<PRCOffer*>* offers = offersAttr->GetValueAddress();

    if (EclipseGame::Get() != 0 && EclipseGame::Get()->GetOnlineFeatures()->offerMgr != 0) {
        ECBase::ECDynArray<AddInItem>* items =
            (ECBase::ECDynArray<AddInItem>*)((Stub*)EclipseGame::Get()->GetOnlineFeatures()->offerMgr)->ReturnThis();
        if (items != 0) {
            for (unsigned int i = 0; i < items->GetCount(); ++i) {
                bool removeOffer = false;
                AddInItem& item = (*items)[i];
                for (unsigned int j = 0; j < item.v1c0.InlineSize(); ++j) {
                    bool found = false;
                    bool isDownloading = (FindDownloadingContent(&item.v1c0[j].name) != -1);
                    bool needsReinstall = false;
                    for (unsigned int k = 0; k < records->GetCount(); ++k) {
                        if ((*records)[k].w1c == item.v1c0[j].name) {
                            found = true;
                            if ((*records)[k].b15e != 0 && (*records)[k].b15f == 0) {
                                needsReinstall = true;
                                break;
                            }
                        }
                    }
                    if (needsReinstall || (!found && !isDownloading)) {
                        bool alreadyInOffers = false;
                        for (unsigned int m = 0; m < offers->size(); ++m) {
                            if (*(*offers)[m]->a0D0.GetValueAddress() == item.w38) {
                                alreadyInOffers = true;
                                break;
                            }
                        }
                        if (!alreadyInOffers) {
                            offers->Add(new PRCOffer(&item));
                            added = true;
                            removeOffer = false;
                        }
                        break;
                    }
                    if (j == item.v1c0.InlineSize() - 1) {
                        removeOffer = true;
                    }
                }
                if (removeOffer) {
                    for (unsigned int m = 0; m < offers->size(); ++m) {
                        if (*(*offers)[m]->a0D0.GetValueAddress() == (*items)[i].w38) {
                            offers->RemoveAt(m);
                            removed = true;
                            break;
                        }
                    }
                }
            }

            for (int i = (int)offers->InlineSize() - 1; i >= 0; --i) {
                bool found = false;
                for (unsigned int j = 0; j < items->GetCount(); ++j) {
                    if (*(*offers)[i]->a0D0.GetValueAddress() == (*items)[j].w38) {
                        (*offers)[i]->a78.Set(*(bool*)&(*items)[j].unk1a4);
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    offers->RemoveAt(i);
                    removed = true;
                }
            }

            if (added || removed) {
                MarkOffersDirty();
            }
        }
    }

    offersAttr->NotifyObservers();
}
