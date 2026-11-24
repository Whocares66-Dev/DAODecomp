#include "StdWString.h"

class PRCGUIShared;

class OnlineFeatures {
public:
    char pad0[0x6d24];
    PRCGUIShared* contentManager2;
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
    void RetryInstall(int contentId);

    ECBase::ECString unk0;
    int unk1C;
};

// FUNCTION: 0x004A8590
void DADM::RetryInstall(int contentId)
{
    if (unk1C == 4) {
        MessageEntry* entry = FindMessageByRequestId(contentId);
        if (entry && (entry->kind == 6 || entry->kind == 13)) {
            ProcessStatusMessage(contentId, &entry->s1, &entry->s2, &entry->s3, 3);
            QueueCommand5(contentId);
        }
    } else if (EclipseGame::Get()) {
        OnlineFeatures* features = EclipseGame::Get()->GetOnlineFeatures();
        PRCGUIShared* context = features->contentManager2;
        if (context) {
            // Dialog callers pass the PRCGUIShared receiver in ECX and the string ID on the stack.
            typedef void (__thiscall *DialogCallback)(PRCGUIShared*, unsigned int);
            reinterpret_cast<DialogCallback>(&GUI::ShowDialogBoxOk)(context, 0x61daf);
        }
    }
}
