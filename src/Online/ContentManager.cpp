#include "EclipseGame.h"
#include "ContentManager.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "PRCDownloadingContent.h"
#include "Stub.h"
#include "PRCOffer.h"
#include "AddInItem.h"
#include "AddInRecord.h"
#include "AddInsManager.h"

template<> std::vector<PRCOffer*>::iterator std::vector<PRCOffer*>::insert(
    std::vector<PRCOffer*>::iterator, PRCOffer* const&);

// From src/Online/0x004AAD80_ContentManager_CopyAddInItemToDownloadingContent.cpp

extern ECBase::ECString DAT_00C2B26C;

static __forceinline ECBase::ECString* getSub(AddInItem* it, unsigned j) {
    ECBase::ECDynArray<PRCItem>& entries = it->v1c0;
    if (j < entries.InlineSize()) {
        if (!(j < entries.InlineSize())) _invalid_parameter_noinfo();
        return &entries.RawFirst()[j].name;
    }
    return &DAT_00C2B26C;
}

static __forceinline AddInItem* getOffer(ECBase::ECDynArray<AddInItem>* arr, unsigned i) {
    if (i < arr->InlineSize()) return &arr->ElementAt(i);
    return &ECBase::ECDynArray<AddInItem>::s_default;
}

static __forceinline AddInRecord* getRecord(ECBase::ECDynArray<AddInRecord>* mgr, unsigned i, const unsigned& offset) {
    if (i < mgr->InlineSize()) {
        if (!(i < mgr->InlineSize())) _invalid_parameter_noinfo();
        return reinterpret_cast<AddInRecord*>(reinterpret_cast<char*>(mgr->RawFirst()) + offset);
    }
    return &ECBase::ECDynArray<AddInRecord>::s_default;
}

// FUNCTION: 0x004AAD80
bool ContentManager::CopyAddInItemToDownloadingContent(const ECBase::ECString& contentId, PRCDownloadingContent* content)
{
    PRCDownloadingContent* dc = content;
    bool found = false;
    OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
    if (f->offerMgr != 0) {
        ECBase::ECDynArray<AddInItem>* arr = f->offerMgr->GetAddInItems();
        if (arr != 0) {
            unsigned count = arr->InlineSize();
            unsigned i = 0;
            if (count > 0) {
                do {
                    AddInItem* item = &(*arr)[i];
                    ECBase::ECDynArray<PRCItem>& attrs = item->v1c0;
                    unsigned n = attrs.InlineSize();
                    unsigned j = 0;
                    if (n > 0) {
                        do {
                            PRCItem* a = &attrs[j];
                            if (a->name == contentId) {
                                dc->a128.Set(item->w118);
                                dc->a150.Set(item->w00);
                                dc->a178.Set(item->wc4);
                                dc->a1a0.Set(item->w168);
                                dc->a1c8.Set(item->wa8);
                                dc->a1f0.Set(item->w1c);
                                dc->a88.Set(*reinterpret_cast<bool*>(&item->unk141));
                                dc->a218.Set(item->w184);
                                dc->aA8.Set(item->w8c);
                                unsigned* p = static_cast<unsigned*>(reinterpret_cast<Stub&>(dc->a68).GetAddress_0xC());
                                *p = *p | 1;
                                dc->a68.NotifyObservers();
                                found = true;
                                break;
                            }
                            j = j + 1;
                        } while (j < n);
                    }
                    i = i + 1;
                } while (i < count);
            }
        }
    }
    return found;
}

// From src/Online/0x004AFAE0_ContentManager_UpdateOfferList.cpp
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

// From src/Online/0x004B0A40_ContentManager_AddDownloadingContentForOffer.cpp
// FUNCTION: 0x004B0A40
void ContentManager::AddDownloadingContentForOffer(const ECBase::ECString& offerId)
{
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
        if (f->offerMgr != 0) {
            ECBase::ECDynArray<AddInItem>* arr = f->offerMgr->GetAddInItems();
            if (arr != 0) {
                int count = (int)arr->InlineSize();
                unsigned search = 0;
                if (0 < count) {
                    while (true) {
                        AddInItem* item = getOffer(arr, search);
                        if (item->w38 == offerId) break;
                        if ((int)++search >= count) return;
                    }
                    unsigned i = search;
                    unsigned j;
                    if (i != (unsigned)-1) {
                        AddInsManager* mgr = EclipseGame::Get()->GetAddInManager();
                        AddInItem* a = static_cast<AddInItem*>(arr->At(i));
                        int n = (int)a->v1c0.InlineSize();
                        j = 0;
                        if (0 < n) {
                            do {
                                AddInItem* selected = getOffer(arr, i);
                                int found = FindDownloadingContent(getSub(selected, j));
                                bool has = false;
                                unsigned k = 0;
                                if (k < mgr->GetCount()) {
                                    volatile unsigned recordOffset = 0;
                                    do {
                                        selected = getOffer(arr, i);
                                        if (getRecord(mgr, k, (const unsigned&)recordOffset)->w1c == *getSub(selected, j)) {
                                            has = true;
                                            break;
                                        }
                                        recordOffset += sizeof(AddInRecord);
                                        ++k;
                                    } while (k < mgr->GetCount());
                                }
                                if (found == -1 && !has) {
                                    selected = getOffer(arr, i);
                                    UpdateDownloadProgress(getSub(selected, j), 3, 0, -1, false, true);
                                }
                                j++;
                            } while ((int)j < n);
                        }
                    }
                }
            }
        }
    }
}
