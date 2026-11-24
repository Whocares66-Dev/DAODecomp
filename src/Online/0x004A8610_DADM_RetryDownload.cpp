#include "StdWString.h"

class PRCGUIShared;

class OnlineFeatures {
public:
    char pad0[0x6d24];
    PRCGUIShared* prcGUIShared;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace GUI {
void __stdcall ShowDialogBoxOk(unsigned int stringId);
}

class DADM {
public:
    struct MessageEntry {
        int requestId;
        ECBase::ECString s1;
        ECBase::ECString s2;
        ECBase::ECString s3;
        int kind;
    };

    MessageEntry* FindMessageByRequestId(int id);
    void ProcessStatusMessage(int requestId, ECBase::ECString* s1, ECBase::ECString* s2,
                              ECBase::ECString* s3, int kind);
    bool QueueCommand5(int value);
    void RetryDownload(int contentId);

    ECBase::ECString unk0;
    int unk1C;
};

// FUNCTION: 0x004A8610
void DADM::RetryDownload(int contentId)
{
    if (unk1C == 4) {
        MessageEntry* msg = FindMessageByRequestId(contentId);
        if (msg && (msg->kind == 1 || msg->kind == 10)) {
            ProcessStatusMessage(contentId, &msg->s1, &msg->s2, &msg->s3, 3);
            QueueCommand5(contentId);
        }
    } else if (EclipseGame::Get()) {
        OnlineFeatures* features = EclipseGame::Get()->GetOnlineFeatures();
        if (features->prcGUIShared) {
            // Dialog callers pass the PRCGUIShared receiver in ECX.
            typedef void (__thiscall *DialogCallback)(PRCGUIShared*, unsigned int);
            reinterpret_cast<DialogCallback>(&GUI::ShowDialogBoxOk)(features->prcGUIShared, 0x61daf);
        }
    }
}
