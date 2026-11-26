#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "EclipseGame.h"
#include "DADM.h"

// FUNCTION: 0x004A5DF0
bool DADM::IsOfferKnown(const ECBase::ECString& name, const ECBase::ECString& key, const ECBase::ECString&)
{
    bool known = false;
    for (unsigned int i = 0; i < offers.InlineSize(); ++i) {
        OfferEntry* entry = offers[i];
        if (entry && entry->first == name && entry->second == key) {
            known = true;
            break;
        }
    }
    if (!known && EclipseGame::Get() != 0) {
        OnlineFeatures* features = EclipseGame::Get()->GetOnlineFeatures();
        if (features->offerMgr != 0) {
            ECBase::ECDynArray<AddInItem>* items = features->offerMgr->GetAddInItems();
            if (items) {
                for (unsigned int i = 0; i < items->GetCount(); ++i) {
                    if ((*items)[i].w38 == key) {
                        known = true;
                        break;
                    }
                }
            }
        }
    }
    return known;
}
