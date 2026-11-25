#include "GameModeController.h"
#include "GameModeData.h"  // verified class header (tools/adopt.py)
class GameModeDialog {
public:
    void EndConversation(void* conversation);
    void AbortConversation();
};


struct ClientExoApp {
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern ClientExoApp* g_clientExoApp;

#include "Conversation.h"


// FUNCTION: 0x007EED70
bool Conversation::LeaveDialogueMode(bool endConversation)
{
    if (endConversation) {
        GameModeDialog* m = (GameModeDialog *)(g_clientExoApp->gameModeController->modes[4]);
        m->EndConversation(this);
        return true;
    }
    if (dialogueModeEntered) {
        GameModeDialog* m = (GameModeDialog *)(g_clientExoApp->gameModeController->modes[4]);
        m->AbortConversation();
        dialogueModeEntered = false;
    }
    return true;
}
