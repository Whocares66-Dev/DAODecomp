// Candidate for 0x004B3E90 PRCGUIShared::HandleMessage_RetryDownloadOrInstallMessage.

#include "RetryDownloadOrInstallMessage.h"  // verified class header (tools/adopt.py)
struct PRCDownloadingContent;

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad0;
    T* begin;
    T* end;
    void* At(unsigned int index);
};
}

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class DADM {
public:
    void RetryInstall(int contentId);
    void RetryDownload(int contentId);
};

class ContentManager {
};

class OnlineFeatures {
public:
    char pad0[0x6d20];
    ContentManager* contentManager;
    char pad1[0x6d2c - 0x6d24];
    int unk6d2c;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class PRCGUIShared {
public:
    bool HandleMessage_RetryDownloadOrInstallMessage(const RetryDownloadOrInstallMessage& message);
};

// FUNCTION: 0x004B3E90
bool PRCGUIShared::HandleMessage_RetryDownloadOrInstallMessage(const RetryDownloadOrInstallMessage& message)
{
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* of = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager* cm = of->contentManager;
        if (cm != 0) {
            ECBase::ECDynArray<PRCDownloadingContent*>* list =
                (ECBase::ECDynArray<PRCDownloadingContent*>*)((Stub*)((char*)cm + 0xa4))->GetAddress_0xC();
            int count = list->begin == 0 ? 0 : (((int)list->end - (int)list->begin) >> 2);
            if ((int)message.unk4 >= 0 && (int)message.unk4 < count) {
                int a = ((SmartData::Attribute*)((char*)*(void**)list->At((int)message.unk4) + 0xd0))->Get();
                int b = ((SmartData::Attribute*)((char*)*(void**)list->At((int)message.unk4) + 0x108))->Get();
                if (a != -1) {
                    OnlineFeatures* of2 = EclipseGame::Get()->GetOnlineFeatures();
                    DADM* dadm = (DADM*)&of2->unk6d2c;
                    if (dadm != 0) {
                        switch (b) {
                        case 6:
                        case 13:
                            dadm->RetryInstall(a);
                            break;
                        case 1:
                        case 10:
                            dadm->RetryDownload(a);
                            break;
                        }
                    }
                    return true;
                }
            }
        }
    }
    return false;
}
