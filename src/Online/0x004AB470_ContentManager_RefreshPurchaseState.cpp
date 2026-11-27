#include "ContentManager.h"
#include "OfferManager.h"
#include "Offer.h"
#include "PRCDownloadingContent.h"
#include "OnlineFeatures.h"
#include "EclipseGame.h"
#include "Stub.h"

extern ECBase::ECString g_emptyString;
extern PRCItem DAT_00C2B26C;

template <class T>
__forceinline T* ElemAt(ECBase::ECDynArray<T>* a, unsigned int i, T* dflt)
{
    if (i < a->InlineSize()) return &a->CheckedAt(i);
    return dflt;
}

// FUNCTION: 0x004AB470
void ContentManager::RefreshPurchaseState()
{
    field_0x17C.Set(false);
    ECBase::ECDynArray<PRCDownloadingContent*>* downloads = field_0xA4.GetValueAddress();
    int dlCount;
    if (downloads->RawFirst() == 0)
        dlCount = 0;
    else
        dlCount = (int)(downloads->RawLast() - downloads->RawFirst());
    if (EclipseGame::Get() == 0)
        return;
    OfferManager* om = EclipseGame::Get()->GetOnlineFeatures()->offerMgr;
    if (om == 0) goto refresh_downloads;
    if (!(g_emptyString == (const wchar_t*)0)) goto refresh_downloads;
    {
        ECBase::ECDynArray<Offer>* offers = (ECBase::ECDynArray<Offer>*)om->GetOfferList();
        ECBase::ECDynArray<AddInItem>* addins = (ECBase::ECDynArray<AddInItem>*)((Stub*)om)->ReturnThis();
        if (offers != 0 && addins != 0) {
            int n = addins->GetCount();
            int osz = offers->size();
            int i = 0;
            if (n > 0) {
                ECBase::ECString* target = field_0xDC.GetValueAddress();
                do {
                    if (((AddInItem*)addins->At(i))->w38 == *target) {
                        bool all = true;
                        unsigned int j = 0;
                        while (j < ElemAt(addins, i, &ECBase::ECDynArray<AddInItem>::s_default)->v1c0.InlineSize()) {
                            bool found = false;
                            for (int k = 0; k < osz; k++) {
                                Offer* o = ElemAt(offers, k, &ECBase::ECDynArray<Offer>::s_default);
                                AddInItem* a2 = ElemAt(addins, i, &ECBase::ECDynArray<AddInItem>::s_default);
                                PRCItem* s = ElemAt(&a2->v1c0, j, &DAT_00C2B26C);
                                if (s->name == o->unk00) {
                                    found = true;
                                    break;
                                }
                            }
                            all = (all && found);
                            j++;
                        }
                        field_0x17C.Set(all);
                        break;
                    }
                    i++;
                } while (i < n);
            }
        }
    }
refresh_downloads:
    for (int d = 0; d < dlCount; d++) {
        PRCDownloadingContent** p1 = ElemAt(downloads, d, &ECBase::ECDynArray<PRCDownloadingContent*>::s_default);
        if ((char)(*p1)->unk260 == 0) {
            PRCDownloadingContent** p2 = ElemAt(downloads, d, &ECBase::ECDynArray<PRCDownloadingContent*>::s_default);
            FillDownloadingContentFromOffer((*ElemAt(downloads, d, &ECBase::ECDynArray<PRCDownloadingContent*>::s_default))->a0e0.GetValueAddress(), *p2);
        }
    }
    MarkProgressDirty();
}
