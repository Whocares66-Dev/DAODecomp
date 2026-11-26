#include "ContentManager.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "AddInsManager.h"
#include "EclipseGame.h"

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
