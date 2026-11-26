#include "OfferManager.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "ContentManager.h"

static __forceinline AddInItem& UncheckedGet(ECBase::ECDynArray<AddInItem>& arr, unsigned int i)
{
    AddInItem* first = (AddInItem* volatile&)arr.RawFirstRef();
    unsigned int sz = first ? (unsigned int)(arr.RawLast() - first) : 0;
    if (i < sz)
        return ((AddInItem* volatile&)arr.RawFirstRef())[i];
    return ECBase::ECDynArray<AddInItem>::s_default;
}

// FUNCTION: 0x00499880
void OfferManager::SendAddInTelemetry()
{
    bool changed = false;
    unsigned int i = 0;
    if (addIns0.GetCount() > 0) {
        ECBase::ECDynArray<AddInItem>& prev = reinterpret_cast<ECBase::ECDynArray<AddInItem>&>(addIns);
        do {
            bool missing = true;
            for (unsigned int j = 0; j < prev.Count(); ++j) {
                if (UncheckedGet(addIns0, i).w38 == UncheckedGet(prev, j).w38) {
                    missing = false;
                    break;
                }
            }
            changed |= missing;
            if (missing && EclipseGame::Get()) {
                ECBase::ECString* name = &UncheckedGet(addIns0, i).w38;
                EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x504f4152, name, 0);
            }
            ++i;
        } while (i < addIns0.GetCount());
        if (changed && EclipseGame::Get()) {
            unk91 = 1;
            OnlineFeatures* online = EclipseGame::Get()->GetOnlineFeatures();
            if (online->contentManager)
                online->contentManager->Refresh(1, 1);
        }
    }
}
