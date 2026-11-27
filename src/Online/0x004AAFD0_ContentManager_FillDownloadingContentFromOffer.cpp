#include "ContentManager.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "Offer.h"
#include "PRCDownloadingContent.h"
#include "ECResMan/ResMan.h"

namespace Online {
void __cdecl ParseReleaseDate(ECBase::ECString* dateText);
}

// FUNCTION: 0x004AAFD0
bool ContentManager::FillDownloadingContentFromOffer(void* contentIdArg, void* contentArg)
{
    const ECBase::ECString& contentId = *reinterpret_cast<const ECBase::ECString*>(contentIdArg);
    PRCDownloadingContent* content = reinterpret_cast<PRCDownloadingContent*>(contentArg);
    bool result = false;
    OnlineFeatures* features = EclipseGame::Get()->GetOnlineFeatures();
    if (features->offerMgr != 0) {
        ECBase::ECDynArray<Offer>* list = reinterpret_cast<ECBase::ECDynArray<Offer>*>(features->offerMgr->GetOfferList());
        if (list != 0) {
            unsigned int count = list->InlineSize();
            for (unsigned int i = 0; i < count; ++i) {
                Offer& offer = (*list)[i];
                if (offer.unk00 == contentId) {
                    if (!offer.unk90.empty()) {
                        content->a128.Set(offer.unk74);
                        if (!ECResMan::Manager()->HasResource(offer.unk74 + L".dds")) {
                            if (!ECResMan::Manager()->HasResource(offer.unk74 + L".png")) {
                                content->a128.Set(L"DefaultAddIn");
                            }
                        }
                        content->a150.Set(offer.unk90);
                        content->a178.Set(offer.unkAC);
                        content->a1a0.Set(offer.unkC8);
                        content->a1c8.Set(offer.unkE4);
                        content->a1f0.Set(offer.unk100);
                        content->a218.Set(offer.unk138);
                        content->a88.Set(*(bool*)&offer.unk170);
                        content->aA8.Set(offer.unk154);
                        *(unsigned char*)&content->unk260 = 1;
                        *content->a68.GetValueAddress() |= 1;
                        content->a68.NotifyObservers();
                        Online::ParseReleaseDate(content->a1c8.GetValueAddress());
                        result = true;
                    }
                    break;
                }
            }
        }
    }
    return result;
}
