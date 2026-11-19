class GameModeDialog {
public:
    void EndConversation(void* conversation);
    void AbortConversation();
};

struct GameModeData {
    GameModeDialog* modes[8];
};

struct GameModeController {
    char pad0[0x58];
    GameModeData* data;
};

struct ClientExoApp {
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern ClientExoApp* g_clientExoApp;

class Conversation {
public:
    char pad0[0x34];
    bool dialogueModeEntered;
    bool LeaveDialogueMode(bool endConversation);
};

// FUNCTION: 0x007EED70
bool Conversation::LeaveDialogueMode(bool endConversation)
{
    if (endConversation) {
        GameModeDialog* m = g_clientExoApp->gameModeController->data->modes[4];
        m->EndConversation(this);
        return true;
    }
    if (dialogueModeEntered) {
        GameModeDialog* m = g_clientExoApp->gameModeController->data->modes[4];
        m->AbortConversation();
        dialogueModeEntered = false;
    }
    return true;
}
