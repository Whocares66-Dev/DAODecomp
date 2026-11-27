#include "LockerManager.h"
#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "GUI/GUICommunityFeatures.h"
#include "ECFileAccess/JPGFileAccess.h"
#include "ECFileAccess/ImageTextInfo.h"
#include "Multithreading/ScopedLock.h"
#include "LocString.h"

extern int DAT_00AF0448;
extern int DAT_00AF0458;
extern LockerUploadRequest g_defaultLockerUploadRequest;

namespace std {
template<> ECBase::ECString& map<ECBase::ECString, ECBase::ECString>::operator[](const ECBase::ECString& key);
}

static __forceinline LockerUploadRequest& AtIndex(ECBase::ECDynArray<LockerUploadRequest>& arr, unsigned int n)
{
    if (arr.RawFirst() != 0 && n < arr.size())
        return arr.ElementAt(n);
    return g_defaultLockerUploadRequest;
}

static __forceinline void SetInfoEntry(ECFileAccess::ImageTextInfo& info, const ECBase::ECString& key, LocString& val)
{
    ECBase::ECString& slot = info.entries[key];
    slot = *val.GetText();
}

// FUNCTION: 0x00495BD0
void LockerManager::FinishUpload(void* locker, int result)
{
    if (unk28fc != 0) {
        ::operator delete((void*)unk28fc);
        unk28fc = 0;
    }

    ECBase::ECString path;
    int kind = 0;
    {
        Multithreading::ScopedLock lock(&mutex2964, true);
        if (list2904.InlineSize() != 0) {
            path = AtIndex(list2904, 0).name24 + AtIndex(list2904, 0).name8;
            kind = AtIndex(list2904, 0).unk60;
            list2904.RemoveAt(0);
        }
    }

    LockerManager* lm = (LockerManager*)locker;
    lm->unk28cc = 0;
    lm->unk28d0 = 0;
    lm->unk28d4 = 0;
    unk0 = 0;

    if (result != -1) {
        IGUISystem* gui = g_clientExoApp->guiSystem;
        if (gui != 0) {
            GUI::GUICommunityFeatures* cf = (GUI::GUICommunityFeatures*)gui->Scene(0x38);
            if (cf != 0) {
                cf->ReadPendingScreenshot();
            } else {
                if (path.size() != 0 && kind >= 5 && kind <= 7) {
                    ECFileAccess::JPGFileAccess jpg(&path, (void*)DAT_00AF0448, (void*)DAT_00AF0458, (void*)2);
                    if (jpg.handle != (void*)-1) {
                        ECFileAccess::ImageTextInfo info(jpg.imageText);
                        SetInfoEntry(info, L"Status", LocString(0x5c000));
                        jpg.WriteExifIfAny(&info);
                    }
                }
            }
        }
    }
}
